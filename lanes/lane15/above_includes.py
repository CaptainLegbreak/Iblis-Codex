#!/usr/bin/env python3
"""above_includes.py: print "unit va" for every `// 0x` declaration above a unit's first #include (pins: leave alone)."""
import glob, re, os
os.chdir(os.environ.get('REPO','/home/claude/Iblis-Codex'))
for f in sorted(set(glob.glob('Source/**/*.cpp', recursive=True) + glob.glob('Source/**/*.CPP', recursive=True))):
    t = open(f, encoding='latin-1').read()
    m = re.search(r'^\s*#include', t, re.M)
    if not m:
        continue
    for va in re.findall(r'//\s*(0x[0-9A-Fa-f]{8})\s*$', t[:m.start()], re.M):
        print(f, va.lower())
        print(va.lower())
