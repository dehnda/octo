#!/usr/bin/env python3
"""Generate compile_commands.json for clangd from the Makefile's flags."""
import json
import os
import sys

if len(sys.argv) != 7:
    sys.exit(
        "usage: gen_compile_commands.py CXX CXXFLAGS CC CFLAGS CXX_SRCS C_SRCS"
    )

cxx, cxxflags, cc, cflags, cxx_srcs, c_srcs = sys.argv[1:]
root = os.getcwd()
entries = []

for src in cxx_srcs.split():
    path = os.path.abspath(src)
    entries.append(
        {
            "directory": root,
            "file": path,
            "arguments": [cxx, *cxxflags.split(), "-c", path],
        }
    )

for src in c_srcs.split():
    path = os.path.abspath(src)
    entries.append(
        {
            "directory": root,
            "file": path,
            "arguments": [cc, *cflags.split(), "-c", path],
        }
    )

with open("compile_commands.json", "w") as f:
    json.dump(entries, f, indent=2)
    f.write("\n")
