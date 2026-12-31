"""The Mac's shaders: rd_gpu_shaders.h's SPIR-V as Metal's language, into rd_gpu_msl.h (after gpu_shaders.sh)

  gpu_msl.py SPIRV_CROSS      RenderDoc has a spirv-cross, in plugins/spirv
"""
import os
import re
import subprocess
import sys
import tempfile

RENDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "render")
# SDL_GPU's places: the uniforms first, then the buffers read, then those written
BUFFERS = {"most": {"Count": 0, "most": 1}, "draws": {"Count": 0, "draws": 1, "args": 2, "most": 3}}
# sums kept as written, where the compiler can be told so
SAFE = "#if __METAL_VERSION__ >= 320\n#pragma METAL fp math_mode(safe)\n#pragma METAL fp contract(off)\n#endif\n"


def main(cross):
    with open(os.path.join(RENDER, "rd_gpu_shaders.h")) as f:
        shaders = re.findall(r"rd_gpu_(\w+)_spirv\[\] = \{(.*?)\};", f.read(), re.S)
    out = ["/* rd_gpu_msl.h  rd_gpu_shaders.h's shaders for Metal, built by port/tools/gpu_msl.py: do not edit */\n"]
    with tempfile.TemporaryDirectory() as d:
        for name, data in shaders:
            spv = os.path.join(d, name)
            with open(spv, "wb") as f:
                f.write(bytes(int(x) for x in re.findall(r"\d+", data)))
            text = subprocess.run([cross, spv, "--msl", "--msl-version", "20300", "--msl-decoration-binding"],
                                  capture_output=True, text=True, check=True).stdout
            for arg, at in BUFFERS.get(name, {}).items():
                text, n = re.subn(r"(& %s \[\[buffer\()\d+" % arg, r"\g<1>%d" % at, text)
                assert n == 1, (name, arg)
            assert "using namespace metal;\n" in text
            text = text.replace("using namespace metal;\n", "using namespace metal;\n" + SAFE, 1)
            lines = [re.sub(r"^ +", lambda m: " " * (len(m.group()) // 4), x) for x in text.splitlines()]
            out.append(f"static const char rd_gpu_{name}_msl[] =")
            out += ['    "%s\\n"' % x.replace("\\", "\\\\").replace('"', '\\"') for x in lines]
            out[-1] += ";\n"
    with open(os.path.join(RENDER, "rd_gpu_msl.h"), "w", newline="\n") as f:
        f.write("\n".join(out))


main(*sys.argv[1:])
