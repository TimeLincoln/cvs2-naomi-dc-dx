"""The game's data, name by name, for a state checksum that every host makes the same (naomi_state.c): each name's
place in its program's data or bss span, the room up to the next name, and an id from its module and name.

  state_syms.py NM OUT.c PREFIX TEXT PROGRAM.o OBJECTS.rsp...   (and OUT.txt: the names, to read)

TEXT lists the names that go by the game's language (port/data/text_names_dc.txt), which are marked.

The lists are the objects between the program's span names, in link order: the game's modules and the host's that
gen_host links into the program (its data, maple.c's), all of them the program's.
"""
import os
import re
import subprocess
import sys


def parse(lines):
    """the data and bss names: (address, size or None, kind, name)"""
    for line in lines:
        f = line.split()
        if len(f) == 4:
            a, s, k, n = int(f[0], 16), int(f[1], 16), f[2], f[3]
        elif len(f) == 3:
            a, s, k, n = int(f[0], 16), None, f[1], f[2]
        else:
            continue
        if k in "dDbB" and not n.startswith((".", "$")):
            yield a, s, k.lower(), n


def nm(tool, args):
    return subprocess.run([tool, "-p", "-S"] + args, capture_output=True, text=True, check=True).stdout.splitlines()


def nm_each(tool, rsps):
    """each object's names, from one run over each list: path -> names"""
    each = {}
    for rsp in rsps:
        for line in nm(tool, ["-A", "@" + rsp]):
            path, _, rest = line.rpartition(":")
            each.setdefault(path.strip('"'), []).append(rest)
    return {path: list(parse(lines)) for path, lines in each.items()}


def base(name):
    """the C name: no leading underscore, no .123 that gcc gives a function's static"""
    return re.sub(r"\.\d+$", "", name[1:] if name.startswith("_") else name)


def fnv(text):
    h = 2166136261
    for c in text.encode():
        h = ((h ^ c) * 16777619) & 0xFFFFFFFF
    return h


def main(tool, out, prefix, text, program, *rsps):
    with open(text) as f:
        text = [line.split() for line in f if line.strip() and line[0] != "#"]

    def part(key, size):
        """the text in a name of size bytes: where, and how many"""
        for name, *at in text:
            if re.fullmatch(name, key.split("#")[0]):
                return (int(at[0], 16), int(at[1], 16)) if at else (0, size)
        return 0, 0

    objects = []
    for rsp in rsps:
        with open(rsp) as f:
            objects += [line.strip().strip('"') for line in f if line.strip()]
    names = nm_each(tool, rsps)
    # who defines each name, in link order: (kind, name) -> [(the game's, module)]
    owners = {}
    for path in objects:
        game = True
        module = re.sub(r"_host$", "", re.sub(r"(\.c)?\.(obj|o)$", "", os.path.basename(path)))
        for a, s, k, n in sorted(names.get(path, []), key=lambda x: x[0]):
            owners.setdefault((k, n), []).append((game, module))
    syms = list(parse(nm(tool, [program])))
    spans = {base(n): a for a, s, k, n in syms if base(n).startswith("span_")}
    rows = []
    for kind, begin, end in (("d", "span_data_begin", "span_data_end"), ("b", "span_bss_begin", "span_bss_end")):
        lo, hi = spans[begin], spans[end]
        mine = sorted((a, s, n) for a, s, k, n in syms if k == kind and lo <= a < hi)
        seen = {}
        ranks = {}
        for i, (a, s, n) in enumerate(mine):
            # the kth of a name in the span is the kth in link order, as the objects' data lies in that order
            k = seen.get(n, 0)
            seen[n] = k + 1
            own = owners.get((kind, n), [])
            if k >= len(own) or not own[k][0]:
                continue
            # writable_strings.py's literals and their table: constant text, laid out differently for each CPU
            if base(n).startswith(("port_text_", "port_strings_")):
                continue
            key = f"{own[k][1]}:{base(n)}"
            r = ranks.get(key, 0)
            ranks[key] = r + 1
            # the room, not an ELF name's own size: Windows' nm gives none, and an assembler module's data after a
            # name without one of its own must be in the same name's piece on every host
            size = (mine[i + 1][0] if i + 1 < len(mine) else hi) - a
            if size > 0:
                rows.append((fnv(f"{kind}:{key}#{r}"), kind == "b", a - lo, size, f"{key}#{r}"))
    rows.sort()
    with open(out, "w", newline="\n") as f:
        f.write('#include "naomi_state.h"\n\n')
        f.write(f"const STATE_SYM {prefix}_state_syms[] = {{\n")
        for id_, bss, off, size, key in rows:
            at, n = part(key, size)
            f.write(f"    {{ 0x{id_:08x}u, {int(bss)}, 0x{off:x}, 0x{size:x}, 0x{at:x}, 0x{n:x} }},\n")
        f.write("};\n")
        f.write(f"const unsigned {prefix}_state_nsyms = {len(rows)};\n")
    with open(re.sub(r"\.c$", ".txt", out), "w", newline="\n") as f:
        for id_, bss, off, size, key in rows:
            f.write(f"{id_:08x} {'b' if bss else 'd'} {off:x} {size:x} {key}\n")
    print(f"{prefix}: {len(rows)} of the game's names in the state checksum")


main(*sys.argv[1:])
