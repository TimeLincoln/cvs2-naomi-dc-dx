"""The Mac's build (experimental), made on Windows after the PC's:

  python tools/mac/build.py PCBUILD VERSION OUT

The game is 32-bit C and a Mac runs 64-bit programs only. So the game, its board and its front end are compiled for a
32-bit machine (WebAssembly), wasm2c turns that into C, and a small host (port/w64) runs it. Programs for both kinds
of Mac and their zip go in OUT.

PCBUILD is the folder of the 32-bit PC build, whose lists and game id this takes. Needs zig 0.15 and mingw's
binutils and ninja on PATH, and:
  WABT        wabt 1.0.42's folder, for wasm2c
  SDL3_MAC    SDL3.xcframework, from SDL's own .dmg, with its LICENSE.txt beside it
  CVS2_DECOMP the decompilation (default: the tree around ports/)
"""
import collections
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import zipfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PORTS = Path(__file__).resolve().parent.parent.parent
PORT = PORTS / "port"
DECOMP = Path(os.environ.get("CVS2_DECOMP", PORTS.parent)).resolve()
PC, VERSION, OUT = Path(sys.argv[1]).resolve(), sys.argv[2], Path(sys.argv[3]).resolve()
WABT, SDL = Path(os.environ["WABT"]), Path(os.environ["SDL3_MAC"])
FRAMEWORK = SDL / "macos-arm64_x86_64/SDL3.framework/Versions/A"
MACS = {"arm64": "aarch64-macos.12.0", "intel": "x86_64-macos.12.0"}
DIRS = ["include", "sys", "render", "nl", "snd", "naomi", "sdl", "net", "game", "w64",
        "ext/gekkonet/include", "ext/monocypher"]

# the machine: the routines' numbers from ROUTINES, its data after them, and the arcade's RAM where the game has it
ROUTINES, DATA = 0x0E000000, 0x0E010000
WASM = ["-target", "wasm32-wasi", "-w", "-DCVS2_RAM_BASE=0x0C000000", "-DCVS2_RAM_SIZE=0x02000000", "-DCVS2_OSC"]
OWN = ["-O2", "-std=gnu17"]
LOOSE = ["-Wno-error=" + w for w in ("implicit-function-declaration", "int-conversion", "incompatible-pointer-types",
                                     "incompatible-function-pointer-types")]
GAME = ["-O1", "-std=gnu89", "-fsigned-char", "-fno-delete-null-pointer-checks", "-fno-builtin-strcpy",
        "-fkeep-persistent-storage-variables", *LOOSE, "-I", DECOMP / "include", "-I", PORT / "include",
        "-include", PORT / "include/port_prefix.h"]
SAME = ["-g0", "-fno-sanitize=undefined", "-fwrapv", "-fno-strict-aliasing", "-ffp-contract=off",
        f"-ffile-prefix-map={PORTS.as_posix()}=.", f"-ffile-prefix-map={OUT.as_posix()}=out"]
# modules that call a routine as another type than its own: those calls go through w64_game.c
OTHER_TYPE = {"nlproj": ["nlDecMatrixPtr", "nlGetMatrix", "nlGetMatrix8", "nlPushMatrix", "nlPopMatrix"],
              "system": ["nlaReadROMDMA", "nlSetIntrFunction"], "pl24": ["pls24_set"], "hit": ["ef_just_dif_set"],
              "obj_disp": ["nlMakeModelViewProjectMatrix"]}
# names at fixed places in RAM, and a call with an argument too many
REWRITE = {"system": [("sys_font_thd", "((NLthd *)0x0C48A180)"), ("sys_spr_thd", "((NLthd *)0x0C488800)")],
           "vms": [("vms_pal_tbl[no], 16 )", "vms_pal_tbl[no] )")]}
REWRITE["sys_init"] = REWRITE["system"]

BOARD = """nl/nl_work nl/nl_math nl/nl_matha naomi/naomi_board sys/fmac_int naomi/naomi_gd naomi/naomi_zip naomi/nl_am
    naomi/test_settings nl/nl_xmtr nl/nl_tex nl/nl_lz nl/nl_sprite nl/nl_strip nl/nl_fog nl/nl_sys nl/nl_obj
    nl/nl_cvs2 nl/nl_print render/rd snd/arm7 snd/aica snd/aica_dsp_jit snd/snd_drv snd/snd_nl snd/s3l""".split()
# what the game's saved state leaves out
OUTSIDE = "naomi/naomi_state naomi/state_min naomi/state_undo sys/state_watch sys/restart".split()
FRONT = """sdl/netplay sdl/netmenu_sdl sdl/lobby_view sdl/main_sdl sdl/hunt sdl/start sdl/input_sdl sdl/menu_sdl
    sdl/sdl_audio sdl/menu_font sdl/menu_look sdl/menu_words sdl/front_art sdl/front_ground sdl/diag sdl/update_check
    sdl/color_file sdl/custom_color sdl/web_links sdl/input_delay net/net_play net/net_replay net/net_code net/net_relay
    net/lobby_relay net/lobby_turn net/net_turn net/lobby net/qr net/net_opts net/net_stats net/net_report net/lobby_report net/lobby_tv
    naomi/state_syms
    ext/monocypher/monocypher w64/w64_guest""".split()
HOST = """w64/w64_host w64/w64_sdl w64/w64_draw render/rd render/rd_soft render/rd_gpu sdl/sdl_save net/net_udp
    net/lobby_link""".split()
CHD = PORT / "ext/libchdr"


def run(*args):
    r = subprocess.run([str(a) for a in args], capture_output=True, text=True, errors="replace",
                       stdin=subprocess.DEVNULL)
    if r.returncode:
        sys.exit("%s ... %s\n%s" % (args[0], " ".join(str(a) for a in args[-3:]), r.stderr[:3000]))
    return r.stdout + r.stderr


def include(dirs):
    return [a for d in dirs for a in ("-I", d)]


def compile_all(jobs):
    """each job's object: (object, source, options...)"""
    def one(job):
        obj, src, *options = job
        obj.parent.mkdir(parents=True, exist_ok=True)
        run("zig", "c++" if str(src).endswith(".cpp") else "cc", *SAME, *options, "-c", src, "-o", obj)
        return obj
    with ThreadPoolExecutor(8) as pool:
        return list(pool.map(one, jobs))


def write(name, text):
    path = OUT / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="latin1", newline="\n")
    return path


def nm(path):
    """a PC object's names: name, kind and place (mingw's _ taken off)"""
    rows = (line.split() for line in run("nm", path).splitlines())
    return [(r[-1][1:], r[-2], int(r[0], 16) if len(r) == 3 else 0) for r in rows]


def game_job(src):
    m, flags, text = src.stem, [], None
    flags += ["-D%s=%s__v" % (n, n) for n in OTHER_TYPE.get(m, [])]
    flags += ["-Dmain=naomi_main"] if m == "system" else []
    if m in REWRITE:
        text = src.read_text("latin1")
        for a, b in REWRITE[m]:
            assert a in text, (m, a)
            text = text.replace(a, b)
    ren = PC / f"gen/arc/obj/{m}.c.obj.ren"
    if ren.exists():        # statics the program's tables point at, given names of their own (gen_host.py)
        text = '#include "%s"\n' % (write(f"src/{m}_text.c", text) if text else src).as_posix()
        for line in ren.read_text().splitlines():
            a, b = (n[1:] for n in line.split())
            text += 'extern __typeof__(%s) %s __attribute__((alias("%s")));\n' % (a, b, a)
    return (OUT / f"arc/{m}.o", write(f"src/{m}.c", text) if text else src, *WASM, *GAME, *flags,
            "-I", src.parent, "-I", DECOMP / "src")


def host_data(program):
    """gen_host.py's host_data.c, its routines named as routines"""
    routines = {n for n, kind, _ in nm(PC / f"{program}.o") if kind in "Tt"}
    text = (PC / f"gen/{program}/host_data.c").read_text()
    text = re.sub(r"extern char (\w+)\[\];", lambda m: f"extern void {m[1]}();" if m[1] in routines else m[0], text)
    text = re.sub(r", (\w+) \+ 0x0 \}", lambda m: f", (char *){m[1]} }}" if m[1] in routines else m[0], text)
    return write(f"src/{program}/host_data.c", text)


def compile_guest():
    """the machine's objects, in the order the saved state needs"""
    port = [*WASM, *OWN, "-fsigned-char", *LOOSE, *include(PORT / d for d in DIRS)]
    lib = [*WASM, *GAME, "-I", DECOMP / "src/lib/libnaomi"]
    decomp = ["-I", DECOMP / "include"]
    first, last = PORT / "game/span_begin.c", PORT / "game/span_end.c"

    listed = run("ninja", "-C", PC, "-t", "compdb")
    commands = json.JSONDecoder().raw_decode(listed[listed.index("["):])[0]
    arc = [Path(c["file"]) for c in commands if "/arc_game.dir/" in c["output"].replace("\\", "/")]
    settings = ["-DPROGRAM=arc_program", "-DPROGRAM_OTHER=test_program", "-DPROGRAM_BSS=0x0C1AC5AC",
                "-DPROGRAM_BSS_END=0x0C2B49C8", "-DPROGRAM_FIGHT=host_fight", "-DPROGRAM_TABLE=0x360",
                "-DPROGRAM_TEST=0"]
    jobs = [(OUT / "arc/span_begin.o", first, *port)] + sorted(game_job(PC / f) for f in arc)
    jobs += [(OUT / f"arc/{s.stem}.o", s, *port, *settings, *decomp) for s in (
        PORT / "game/program.c", host_data("arc"), PORT / "naomi/maple.c", PORT / "game/fight.c",
        PORT / "game/draw_wrap.c", PORT / "game/lz16_wrap.c")]
    jobs += [(OUT / "arc/w64_game.o", PORT / "w64/w64_game.c", *port, *decomp), (OUT / "arc/span_end.o", last, *port)]

    # the test program, each of its names with test_ before it, as the game has some of the same
    names = [n for n, kind, _ in nm(PC / "gen/test/all.o") if kind in "TDBRC"]
    test = DECOMP / "src/test"
    rename = ["-include", write("src/test/names.h", "".join(f"#define {n} test_{n}\n" for n in names)),
              "-I", test, "-DnlSetIntrFunction=nlSetIntrFunction__v"]
    settings = ["-DPROGRAM=test_program", "-DPROGRAM_BSS=0x0C056550", "-DPROGRAM_BSS_END=0x0C138874",
                "-DPROGRAM_TABLE=0x3C0", "-DPROGRAM_TEST=1"]
    jobs += [(OUT / f"test/{s.stem}.o", s, *port, *rename, *settings, *decomp) for s in (
        first, host_data("test"), PC / "gen/test/host_stubs.c", PORT / "game/program.c", PORT / "naomi/maple.c", last)]
    jobs += [(OUT / f"test/{m}.o", test / f"{m}.c", *WASM, *GAME, *rename, "-Dmain=naomi_main")
             for m in ("main", "test_mode", "test_sys", "work")]

    for end in ("begin", "end"):
        text = "char host_span_data_%s[4] = { 1 }, host_span_bss_%s[4];\n" % (end, end)
        jobs.append((OUT / f"board/span_{end}.o", write(f"src/span_{end}.c", text), *port))
        if end == "begin":
            jobs.append((OUT / "board/nlproj.o", DECOMP / "src/lib/libnaomi/nlproj.c", *lib,
                         *["-D%s=%s__v" % (n, n) for n in OTHER_TYPE["nlproj"]]))
            jobs += [(OUT / f"board/{Path(s).name}.o", PORT / f"{s}.c",
                      *(lib if s in ("nl/nl_work", "nl/nl_math", "nl/nl_matha") else port), *decomp) for s in BOARD]
    jobs += [(OUT / f"outside/{Path(s).name}.o", PORT / f"{s}.c", *port) for s in OUTSIDE]

    deps = CHD / "deps"
    chd = ["-DNDEBUG", "-DZ7_ST", "-DMINIZ_NO_ARCHIVE_APIS", "-DMINIZ_NO_DEFLATE_APIS", "-DMINIZ_NO_STDIO",
           "-DMINIZ_NO_TIME", "-DWANT_RAW_DATA_SECTOR=0", "-DWANT_SUBCODE=0", "-DVERIFY_BLOCK_CRC=0",
           "-DLOWRAM_TARGET=0", *include([CHD / "include", CHD / "include/dr_libs", deps / "lzma-26.02/include",
                                          deps / "miniz-3.1.2", deps / "zstd-1.6.0"])]
    jobs += [(OUT / f"chd/{s.stem}.o", s, *WASM, "-O2", *chd) for s in [
        *sorted((CHD / "src").glob("*.c")), deps / "lzma-26.02/src/LzmaDec.c", deps / "miniz-3.1.2/miniz.c",
        deps / "zstd-1.6.0/zstddeclib.c"]]

    gekko = ["-DGEKKONET_NO_ASIO", "-DGEKKONET_STATIC", "-DNDEBUG"]
    front = [*port, *gekko, "-DCVS2_ARCADE", "-DCVS2_NETPLAY", "-DCVS2_SDL3", "-DRD_SDL3", "-DSDL_MAIN_HANDLED",
             "-D_WASI_EMULATED_SIGNAL", "-D_WASI_EMULATED_PROCESS_CLOCKS", f'-DCVS2_VERSION_STR="{VERSION}"',
             "-I", OUT / "include", "-I", PC / "gen"]
    jobs += [(OUT / f"front/{Path(s).name}.o", PORT / f"{s}.c", *front,
              *(["-Dmain=front_main"] if s == "sdl/main_sdl" else [])) for s in FRONT]
    # GekkoNet without C++'s exceptions: a try is a plain block
    net = PORT / "ext/gekkonet"
    jobs += [(OUT / f"front/gk_{s.stem}.o", s, *WASM, "-O2", "-std=c++20", "-fno-exceptions", "-Dtry=if(1)",
              "-Dcatch(x)=else if(0)", *gekko, *include([net / "include", net / "include/private", net / "thirdparty"]))
             for s in sorted((net / "src").glob("*.cpp"))]
    return compile_all(jobs), front


def link_guest(objects):
    empty = write("src/empty.c", "int main(void) { return 0; }\n")
    linked = run("zig", "build-exe", "-target", "wasm32-wasi", "-lc", "--verbose-link", empty,
                 f"-femit-bin={OUT / 'empty.wasm'}")
    libs = sorted(set(re.findall(r"\S+[\\/](?:libc|libcompiler_rt)\.a", linked.splitlines()[-1])))
    assert len(libs) == 2, libs
    write("objects.rsp", "\n".join(Path(o).as_posix() for o in [*objects, *libs]))
    run("zig", "wasm-ld", "--no-entry", "--allow-undefined", f"--table-base={ROUTINES}", f"--global-base={DATA}",
        "-z", "stack-size=4194304", "--initial-memory=402653184", "--export-table", "--export=__stack_pointer",
        "--export=__wasm_call_ctors", "--export-dynamic", "--wrap=lz_unpack16", "--wrap=rd_quality",
        "--wrap=GameTrans", "--wrap=SysTrans2", f"-Map={OUT / 'front.map'}", "-o", OUT / "front.wasm",
        "@" + str(OUT / "objects.rsp"))


def leb(b, p):
    value = shift = 0
    while True:
        value |= (b[p] & 127) << shift
        shift += 7
        p += 1
        if b[p - 1] < 128:
            return value, p


def sections(b):
    p = 8
    while p < len(b):
        kind = b[p]
        size, p = leb(b, p + 1)
        yield kind, p
        p += size


def state_names():
    """Netplay compares sums of the state's variables by name, the same on every host. gen/arc/state_syms.txt has the
    PC's list; this finds each in the machine. Two statics of one name in a module are told apart by what they hold"""
    b = (OUT / "front.wasm").read_bytes()
    data = []
    for kind, p in sections(b):
        if kind == 11:
            count, p = leb(b, p)
            for _ in range(count):
                place, p = leb(b, p + 2)        # after its kind and i32.const
                size, p = leb(b, p + 1)         # after end
                data.append((place, b[p:p + size]))
                p += size

    ends, rows, module, section = {}, [], "", ""
    for line in (OUT / "front.map").read_text(errors="replace").splitlines():
        m = re.match(r"\s*([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)\s+(\S.*)", line)
        if not m:
            continue
        place, size, name = int(m[1], 16), int(m[2], 16), m[3].strip()
        if name in (".data", ".bss"):
            section = name[1]
        elif re.search(r"\.o:\(", name):
            module = re.search(r"([^\\/]+)\.o:\(", name)[1]
        elif name.startswith("span_"):
            ends.setdefault(name, place)
        elif section:
            rows.append((place, size, section, module, name))
    here = collections.defaultdict(list)
    for place, size, kind, module, name in sorted(rows):
        start, end = (ends[f"span_{'data' if kind == 'd' else 'bss'}_{e}"] for e in ("begin", "end"))
        if start <= place < end:
            here[module + ":" + re.sub(r"\.\d+$", "", name).split(".")[-1]].append((place - start, size, kind))

    pc = PC / "arc.o"
    at = {n: v for n, _, v in nm(pc)}["span_data_begin"]
    run("objcopy", "-O", "binary", "-j", ".data", pc, OUT / "pc_data.bin")
    pc_data = (OUT / "pc_data.bin").read_bytes()[at:]
    relocs = run("objdump", "-r", "-j", ".data", pc)
    pointers = {int(m, 16) - at for m in re.findall(r"^([0-9a-f]{8}) dir32", relocs, re.M)}
    start = ends["span_data_begin"]
    base, held = max((s for s in data if s[0] <= start), key=lambda s: s[0])
    held = held[start - base:]

    def same(there, size, kind):
        """does a place in the machine hold what the PC's does"""
        place, room, k = there
        if kind == "b":
            return k == "b" and room <= size < room + 64
        if k == "b":
            return not any(here_pc[:size])
        n = min(size, room)
        for i in range(0, n, 4):
            word = held[place + i:place + min(i + 4, n)]
            if offset + i in pointers:
                if struct.unpack("<I", word)[0] < 0x0C000000:
                    return False
            elif here_pc[i:i + 4][:len(word)] != word:
                return False
        return True

    listed = [line.split() for line in (PC / "gen/arc/state_syms.txt").read_text().splitlines()]
    out, constant = [], here["pl03:tbl"][:1]
    for ident, kind, offset, size, key in sorted(listed, key=lambda r: int(r[2], 16)):
        offset, size = int(offset, 16), int(size, 16)
        here_pc = pc_data[offset:offset + size] if kind == "d" else b""
        name = key.split("#")[0]
        fits = [t for t in here[name] if same(t, size, kind)] or (here[name] if len(here[name]) == 1 else [])
        if not fits and name == "pl0a:tbl":     # its routine is never called, and left out: any constant will do
            fits = constant
        elif fits:
            fits = [t for t in fits if t[1] == size] or fits
            here[name].remove(fits[0])
        if not fits:
            sys.exit("no place in the machine for " + key)
        place, room, k = fits[0]
        out.append((int(ident, 16), k == "b", place, min(size, room)))
    text = '#include "naomi_state.h"\nconst STATE_SYM arc_state_syms[] = {\n'
    text += "".join("    { 0x%08xu, %d, 0x%x, 0x%x, 0, 0 },\n" % r for r in sorted(out))
    return text + "};\nconst unsigned arc_state_nsyms = %d;\n" % len(out)


def indirect_calls(files):
    """C lets the game call a routine through a table with more or fewer arguments than it takes; the machine doesn't.
    Such calls go through an adapter that drops the extra ones and gives 0 for the missing ones"""
    b = (OUT / "front.wasm").read_bytes()
    p = next(p for kind, p in sections(b) if kind == 1)
    count, p = leb(b, p)
    types = []
    for _ in range(count):
        size, p = leb(b, p + 1)
        takes, p = b[p:p + size], p + size
        size, p = leb(b, p)
        types.append((takes, b[p:p + size]))
        p += size
    text = "".join(f.read_text() for f in files)
    called = sorted({int(n) for n in re.findall(r"CALL_INDIRECT\([^\n]*?w2c_guest_t(\d+),", text)})
    routines = sorted({int(n) for n in re.findall(r"\{RefFunc, w2c_guest_t(\d+),", text)})
    ident = dict(re.findall(r'FUNC_TYPE_EXTERN_T\(w2c_guest_t(\d+)\) = ("(?:\\x[0-9a-f]{2})+")', text))
    c_type = {0x7F: "u32", 0x7E: "u64", 0x7D: "f32", 0x7C: "f64"}
    adapters, table = "", ""
    for x in called:
        for y in routines:
            (gives, wants), (takes, returns) = types[x], types[y]
            n = min(len(gives), len(takes))
            if x == y or gives[:n] != takes[:n] or (wants and returns and wants != returns):
                continue
            kinds = [c_type[wants[0]] if wants else "void", c_type[returns[0]] if returns else "void"]
            params = ", ".join(["void* m"] + ["%s a%d" % (c_type[t], i) for i, t in enumerate(gives)])
            cast = ", ".join(["void*"] + [c_type[t] for t in takes])
            passed = ", ".join(["m"] + ["a%d" % i if i < n else "0" for i in range(len(takes))])
            call = f"(({kinds[1]}(*)({cast}))to)({passed});"
            body = "return " + call if wants and returns else call + (" return 0;" if wants else "")
            adapters += f"static {kinds[0]} f{x}_{y}({params}) {{ {body} }}\n"
            table += f"    {{ {ident[str(x)]}, {ident[str(y)]}, (wasm_rt_function_ptr_t)f{x}_{y} }},\n"
    write("c/adapters.h", adapters + "static const ADAPTER adapters[] = {\n" + table + "};\n")


def machine_c():
    """the machine as C, and what wasm2c does another way than the game needs"""
    (OUT / "c").mkdir(exist_ok=True)
    run(WABT / "bin/wasm2c", OUT / "front.wasm", "-n", "guest", "--num-outputs", "14", "-o", OUT / "c/front_c.c")
    files = sorted((OUT / "c").glob("front_c_*.c"))
    indirect_calls(files)
    for f in [*files, OUT / "c/front_c-impl.h"]:
        text = f.read_text()
        # the table of routines is as long as it is, though their numbers start at ROUTINES
        text = re.sub(r"(allocate_funcref_table\(&\S+, )(\d+), (\d+)\)",
                      lambda m: "%s%d, %d)" % (m[1], int(m[2]) - ROUTINES, int(m[3]) - ROUTINES), text)
        text = re.sub(r"(funcref_table_init\(&\S+, \S+, \d+, )(\d+)u",
                      lambda m: "%s%du" % (m[1], int(m[2]) - ROUTINES), text)
        text = re.sub(r"(function_table\.data\[)(var_\w+)(\]\.module_instance)", rf"\1(\2) - {ROUTINES}u\3", text)
        text = re.sub(r"#define CALL_INDIRECT\(table.*?__VA_ARGS__\)\)\n",
                      "wasm_rt_function_ptr_t w64_routine(const wasm_rt_funcref_t* r, const char* type);\n"
                      "#define CALL_INDIRECT(table, t, ft, x, ...) \\\\\n"
                      f"    ((x) - {ROUTINES}u < table.size ? (void)0 : TRAP(CALL_INDIRECT), \\\\\n"
                      f"     ((t)w64_routine(&table.data[(x) - {ROUTINES}u], ft))(__VA_ARGS__))\n", text, flags=re.S)
        # a division by 0 gives 0, as the SH-4's routine does
        text = re.sub(r"(\(\(UNLIKELY\(\(y\) == 0\)\)\s*\?\s*)TRAP\(DIV_BY_ZERO\)", r"\g<1>0", text)
        f.write_text(text, newline="\n")
    return files


def compile_host(files):
    runtime = WABT / "share/wabt/wasm2c"
    shared = ["-w", "-O2", *include([OUT / "c", OUT / "include", WABT / "include", *(PORT / d for d in DIRS)]),
              "-DWASM_RT_TRAP_HANDLER=w64_trap", "-DGEKKONET_STATIC", "-DRD_SDL3", "-DCVS2_SDL3"]
    for mac, target in MACS.items():
        run_jobs = [(OUT / f"{mac}/{s.stem}.o", s, "-target", target, *shared) for s in [
            *files, runtime / "wasm-rt-impl.c", runtime / "wasm-rt-mem-impl.c", PORT / "w64/w64_calls.c"]]
        run_jobs += [(OUT / f"{mac}/{Path(s).name}.o", PORT / f"{s}.c", "-target", target, *shared, "-std=gnu17",
                      "-Dsection(x)=") for s in HOST]
        objects = compile_all(run_jobs)
        shutil.copyfile(FRAMEWORK / "SDL3", OUT / f"{mac}/libSDL3.dylib")
        run("zig", "cc", "-target", target, "-o", OUT / f"cvs2-{mac}", *objects, OUT / f"{mac}/libSDL3.dylib",
            "-Wl,-rpath,@executable_path", "-Wl,-S")


def package():
    files = {f"cvs2-{mac}": OUT / f"cvs2-{mac}" for mac in MACS}
    files["play.command"] = PORTS / "tools/mac/play.command"
    files["SDL3.framework/Versions/A/SDL3"] = FRAMEWORK / "SDL3"
    files["SDL3.framework/Versions/A/Resources/Info.plist"] = FRAMEWORK / "Resources/Info.plist"
    files["README.md"], files["PLAYING.md"] = PORTS / "MAC.md", PORT / "dist/PLAYING.md"
    files["LICENSE.txt"], files["NOTICE.md"] = PORTS / "LICENSE", PORTS / "NOTICE.md"
    if not files["LICENSE.txt"].exists():       # the public tree has one, at its top
        files["LICENSE.txt"] = PORTS.parent / "LICENSE"
    files["LICENSE-SDL3.txt"] = SDL.parent / "LICENSE.txt"
    files["LICENSE-wabt.txt"] = PORTS / "tools/mac/LICENSE-wabt.txt"
    path = OUT / f"cvs2-mac-{VERSION}-experimental.zip"
    with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
        for name, src in files.items():
            info = zipfile.ZipInfo(f"cvs2-mac/{name}", (2026, 1, 1, 0, 0, 0))
            info.create_system, info.compress_type = 3, zipfile.ZIP_DEFLATED
            runs = name.startswith("cvs2-") or name in ("play.command", "SDL3.framework/Versions/A/SDL3")
            info.external_attr = (0o100755 if runs else 0o100644) << 16
            z.writestr(info, src.read_bytes())
    print(path)


def main():
    shutil.copytree(FRAMEWORK / "Headers", OUT / "include/SDL3", dirs_exist_ok=True)
    objects, front = compile_guest()
    names = write("src/arc_state_syms.c", '#include "naomi_state.h"\nconst STATE_SYM arc_state_syms[1];\n'
                                          "const unsigned arc_state_nsyms;\n")
    # linked once for the places of the state's names, and again with their list
    objects += compile_all([(OUT / "front/arc_state_syms.o", names, *front)])
    link_guest(objects)
    text = state_names()
    compile_all([(OUT / "front/arc_state_syms.o", write("src/arc_state_syms.c", text), *front)])
    link_guest(objects)
    assert state_names() == text
    compile_host(machine_c())
    package()


main()
