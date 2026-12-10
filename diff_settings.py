# asm-differ settings (third_party/asm-differ/diff.py).
# Compares a function in the original binary with the same function in our build.
#
# Usage (inside WSL, repo root):
#   ~/.venvs/cb2/bin/python third_party/asm-differ/diff.py -mwo func_8001C0D4
#     -m: run make first   -w: watch for source changes   -o: compare .o (needs expected/)
#   ~/.venvs/cb2/bin/python third_party/asm-differ/diff.py --format plain func_8001C0D4
#
# Main executable only for now; overlays need their own image/map (step for later).


def apply(config, args):
    config["arch"] = "mipsel"
    config["baseimg"] = "disc/SCUS_943.58"
    config["myimg"] = "build/SCUS_943.58"
    config["mapfile"] = "build/scus_943.58.map"
    config["map_format"] = "gnu"
    config["source_directories"] = ["src", "include", "asm"]
    config["objdump_executable"] = "mips-linux-gnu-objdump"
    config["makeflags"] = ["PYTHON=/root/.venvs/cb2/bin/python"]
    config["build_dir"] = "build/"
    config["expected_dir"] = "expected/"
