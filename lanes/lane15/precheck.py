#!/usr/bin/env python3
"""precheck.py <workdir>: for every line the change adds to a header, find other declarations or static
definitions of the same name in the header's includers that would clash (different type, static copy).
Appends the clashing addresses to <workdir>/exclude.extra."""
import json, os, re, sys, subprocess, glob, collections
W = sys.argv[1]
os.chdir(os.environ.get('REPO','/home/claude/Iblis-Codex'))
diff = subprocess.run(['git', 'diff', '-U0', '--', 'Source/D2Client/D2ClientFuncs.h', 'Source/Include'], capture_output=True, text=True).stdout
added = []
hdr = None
for l in diff.split('\n'):
    if l.startswith('+++ '):
        hdr = l[6:]
    elif l.startswith('+') and not l.startswith('+++'):
        m = re.search(r'//\s*(0x[0-9A-Fa-f]{8})\s*$', l)
        if m:
            added.append((hdr, l[1:].strip(), m.group(1).lower()))
def norm(s):
    s = re.sub(r'//.*', '', s)
    s = re.sub(r'\bextern\s+"C"\s*', '', s)
    s = re.sub(r'\bextern\s+', '', s)
    s = re.sub(r'\b(struct|union|class|enum)\s+', '', s)
    s = re.sub(r'\s+', ' ', s).strip().rstrip(';').strip()
    # drop parameter names: keep types only
    if '(' in s:
        head, rest = s.split('(', 1)
        params = rest.rsplit(')', 1)[0]
        ps = []
        for p in params.split(','):
            p = p.strip()
            p = re.sub(r'\s*\b[A-Za-z_]\w*\s*((\[[^\]]*\])*)$', lambda m: m.group(1) if re.search(r'[\w\*&\]]\s+[A-Za-z_]\w*\s*(\[[^\]]*\])*$', p) else m.group(0), p) if p not in ('void', '') else p
            ps.append(re.sub(r'\s+', '', p))
        s = re.sub(r'\s+', '', head) + '(' + ','.join(x for x in ps if x != 'void') + ')'
    else:
        s = re.sub(r'\s+', '', s)
    return s
srcs = sorted(set(glob.glob('Source/**/*.cpp', recursive=True) + glob.glob('Source/**/*.CPP', recursive=True) +
                  glob.glob('Source/**/*.h', recursive=True)))
texts = {f: open(f, encoding='latin-1').read() for f in srcs}
gens = {}
for f in srcs:
    g = 'gen/data/' + os.path.splitext(f)[0] + '.inc'
    if os.path.exists(g):
        gens[f] = open(g, encoding='latin-1').read()
inc_re = re.compile(r'^\s*#include\s+"([^"]+)"', re.M)
def includers(h):
    b = os.path.basename(h); closed = {b}; grew = True
    hs = {os.path.basename(f): set(inc_re.findall(t)) for f, t in texts.items() if f.lower().endswith('.h')}
    while grew:
        grew = False
        for x, ii in hs.items():
            if x not in closed and ii & closed:
                closed.add(x); grew = True
    return {f for f, t in texts.items() if set(os.path.basename(i) for i in inc_re.findall(t)) & closed or os.path.basename(f) in closed}
incl = {}
bad = set()
for hdr, line, va in added:
    if hdr not in incl:
        incl[hdr] = includers(hdr)
    name = re.search(r'([A-Za-z_]\w*)\s*(\(|\[|;)', re.sub(r'//.*', '', line))
    if not name:
        continue
    nm = name.group(1)
    want = norm(line)
    pat = re.compile(r'^(?![ \t])([^\n;{}#]*\b%s\b\s*[\(\[;][^\n]*)$' % re.escape(nm), re.M)
    for f, t in texts.items():
        if f == hdr or f not in incl[hdr]:
            continue
        for m in list(pat.finditer(t)) + list(pat.finditer(gens.get(f, ''))):
            l = m.group(1)
            code = re.sub(r'//.*', '', l).strip()
            if not code or code.startswith('return') or '=' in code.split('(')[0]:
                continue
            if code.endswith('{') or not code.endswith(';'):
                # a definition line: a static one with the same name clashes
                if re.match(r'^(static|inline|__inline)\b', code) and code.endswith(')') or (code.endswith('{') and code.startswith('static')):
                    bad.add(va); print('static def', nm, va, f)
                continue
            if code.startswith('typedef') or code.startswith('#'):
                continue
            got = norm(code)
            if re.sub(r'\[[^\]]*\]', '[]', got) == re.sub(r'\[[^\]]*\]', '[]', want):
                continue
            if got != want:
                if re.match(r'^static\b', code) or got.split('(')[0] != want.split('(')[0] or '(' not in got or True:
                    bad.add(va); print('clash', nm, va, f, '|', got, '!=', want)
                break
tdu = [f for f in texts if re.search(r'typedef[^;]*\bUnicode\s*;', texts[f]) and f in incl.get('Source/D2Client/D2ClientFuncs.h', set())]
if tdu and not re.search(r'^struct Unicode;', open('Source/D2Client/D2ClientFuncs.h').read().split('// 0x007C89CC')[0], re.M):
    for hdr, line, va in added:
        if hdr.endswith('D2ClientFuncs.h') and re.search(r'\bUnicode\b', line):
            bad.add(va); print('Unicode typedef in', tdu[0], va)
with open(W + '/exclude.extra', 'a') as f:
    for v in sorted(bad):
        f.write(v + '\n')
print('%d added lines, %d clash' % (len(added), len(bad)))
