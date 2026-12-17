#!/usr/bin/env python3
"""Prints docs/coverage.md from the output of build/engine_coverage (see tests/engine_coverage.m) and the KPTool enum names."""

import re, sys

header = open("src/App/KPCanvasView.h").read()
body = header[header.index("typedef NS_ENUM(NSInteger, KPTool) {") :]
body = body[: body.index("};")]
names = re.findall(r"\bKPTool(\w+)", body)
lines = {}
for l in open(sys.argv[1]):
    m = re.match(r"tool (\d+): engine lines (\d+)", l)
    if m:
        lines[int(m.group(1))] = int(m.group(2))
eng = [n for i, n in enumerate(names) if lines.get(i, 0)]
shell = [n for i, n in enumerate(names) if i in lines and not lines[i]]
print("# Tools on the engine path\n")
print(
    f"`tests/engine_coverage.m` presses each of the {len(lines)} tools of the shell with real mouse events under `KP3D_ENGINE=1` and"
)
print(
    "counts the trace lines they leave. Regenerate with `tools/engine_coverage.py build/coverage.txt > docs/coverage.md`.\n"
)
print(f"On the engine path ({len(eng)}): " + ", ".join(eng) + ".\n")
print(f"Still on the shell's own code ({len(shell)}): " + ", ".join(shell) + ".\n")
