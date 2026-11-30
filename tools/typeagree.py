#!/usr/bin/env python3
"""Make a module's declarations agree with their definitions' types (link debt's type_disagreement).

  python tools/typeagree.py --module M [--debt out/ordinary/LINK_DEBT.json] [--halve] [--dry-run]

For every type_disagreement reference from a unit of module M (Source/M/...), the unit's own declaration of that
address (a file-scope line ending in `// 0xVA`, a function prototype or an extern) is rewritten to the definition's
prototype: the exact return and parameter types, the calling convention and C linkage. A Windows typedef the unit
doesn't know (BOOL, DWORD, ...) is written as its plain type, a function-pointer typedef only the definition's file
has is written out in place, and a struct the unit has not declared gets a forward declaration on the line before.
A decompiler's parameter names (a1, v12) are left out.

--halve builds each changed unit and keeps only the edits it stays equal with (all at once, then halves of a failing
set), so one disagreement a caller depends on doesn't cost the unit's others. Without it the tool only edits text,
every candidate at once. Verify with tools/bulkverify.py, which sends back each unit the
change makes unequal:

  python tools/bulkverify.py --cmd "python tools/typeagree.py --module D2Client" --branch lane12/bulk-types-d2client
"""
import collections, json, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import genheaders as G

WIN = [('BOOL', 'int'), ('DWORD', 'unsigned long'), ('WORD', 'unsigned short'), ('BYTE', 'unsigned char'),
       ('LPCSTR', 'const char*'), ('LPSTR', 'char*'), ('LPVOID', 'void*'), ('HANDLE', 'void*'), ('UINT', 'unsigned int')]


def opt(a, name, default=None):
    return a[a.index(name) + 1] if name in a else default


_fd, _td = {}, {}


def defproto(df, va):
    if df not in _fd:
        _fd[df] = {v.lower(): (n, s, c, w) for v, n, s, c, w in G.function_defs(df)}
    return _fd[df].get(va)


def typedefs(df):
    if df not in _td:
        m = {}
        for mm in re.finditer(r'(?m)^typedef\s+([^;()]+?)\s*\(\s*(__\w+\s*)?\*\s*(\w+)\s*\)\s*\(([^;]*)\)\s*;', G.read(df)):
            m[mm.group(3)] = (mm.group(1).strip(), (mm.group(2) or '').strip(), mm.group(4).strip())
        _td[df] = m
    return _td[df]


def expand(sig, df, unit_text):
    for w, rep in WIN:
        if re.search(r'\b%s\b' % w, sig) and not re.search(r'\b%s\b' % w, unit_text):
            sig = re.sub(r'\b%s\b' % w, rep, sig)
    for nm, (ret, cc, args) in typedefs(df).items():
        if re.search(r'\b%s\b' % nm, sig) and not re.search(r'typedef[^;]*\b%s\b' % nm, unit_text):
            sig = re.sub(r'\b%s\s+(\w+)' % nm, lambda m: '%s (%s* %s)(%s)' % (ret, (cc + ' ') if cc else '', m.group(1), args), sig)
            sig = re.sub(r'\b%s\b' % nm, '%s (%s*)(%s)' % (ret, (cc + ' ') if cc else '', args), sig)
    return re.sub(r'\s*\b[av]\d+\s*(?=[,)])', '', sig)


def unit_equal(u):
    env = dict(os.environ, WINEDEBUG='-all'); env.pop('TMPDIR', None)
    subprocess.run([sys.executable, 'tools/build.py', '-j', '1', '--files', u], env=env, capture_output=True)
    try:
        return json.load(open(os.path.join('out', 'obj', u.replace('/', '_').rsplit('.', 1)[0] + '.json'))).get('status') == 'EQUAL'
    except (OSError, ValueError):
        return False


def main():
    a = sys.argv[1:]
    if '--module' not in a:
        print(__doc__); return 0
    mod = opt(a, '--module')
    d = json.load(open(opt(a, '--debt', os.path.join('out', 'ordinary', 'LINK_DEBT.json'))))
    by_unit = collections.defaultdict(collections.Counter)
    for x in d['items']:
        if x['category'] == 'type_disagreement' and x['unit'].split('/')[1:2] == [mod]:
            by_unit[x['unit']][(x['address'].lower(), x['defining_file'])] += x['refs']
    changed, n_edits, n_refs = [], 0, 0
    for u, cnt in sorted(by_unit.items()):
        if not os.path.exists(u):
            continue
        t = G.read(u); lines = t.split('\n'); edits = {}
        for (va, df), refs in cnt.most_common():
            if not df or not df.lower().endswith(('.cpp', '.c')) or not os.path.exists(df):
                continue
            p = defproto(df, va)
            if not p or p[3]:
                continue
            name, sig, c, _ = p
            sig = expand(sig, df, t)
            proto = ('extern "C" ' if c else '') + sig + ';'
            fwd = ''.join('struct %s;\n' % nm for nm in sorted(set(re.findall(r'\b([A-Z]\w*Strc)\b', sig)))
                          if not re.search(r'\b%s\b' % nm, t))
            for i, line in enumerate(lines):
                mm = G.VA_TAIL.search(line.rstrip('\r'))
                if not mm or mm.group(1).lower() != va or line[:1].isspace() or i in edits:
                    continue
                code = line[:mm.start()].rstrip()
                dn, kind = G.declared_name(code)
                if dn != name or kind != 'func' or not code.endswith(';') or code.startswith(('static', 'typedef')):
                    continue
                pre = 'extern ' if code.startswith('extern ') and not code.startswith('extern "C"') and not c else ''
                cr = '\r' if line.endswith('\r') else ''
                new = fwd.replace('\n', cr + '\n') + pre + proto + ' // ' + G.va_fmt(va) + cr
                if G.squash(new) != G.squash(line):
                    edits[i] = new; n_refs += refs
        if edits and '--halve' in a and '--dry-run' not in a:
            # keep only the edits the unit stays equal with: all at once, then halves of a failing set
            def put(sel):
                ls = list(lines)
                for i in sel:
                    ls[i] = edits[i]
                G.write(u, '\n'.join(ls))
            def equal(sel):
                put(sel)
                return unit_equal(u)
            lines_idx = sorted(edits)
            keep, stack = [], [sorted(edits)]
            while stack:
                sl = stack.pop()
                if equal(keep + sl):
                    keep += sl; continue
                if len(sl) > 1:
                    h = len(sl) // 2
                    stack.append(sl[h:]); stack.append(sl[:h])
            put(keep)
            dropped = len(edits) - len(keep)
            edits = {i: edits[i] for i in keep}
            print('  %s: %d kept, %d left (the unit changes with them)' % (u, len(keep), dropped), flush=True)
            for i in sorted(set(lines_idx) - set(keep)):
                mm = G.VA_TAIL.search(lines[i].rstrip('\r'))
                print('    left: %s %s' % (mm.group(1) if mm else '?', G.declared_name(lines[i][:mm.start()].rstrip() if mm else lines[i])[0]), flush=True)
            if not edits:
                continue
        if edits:
            for i, new in edits.items():
                lines[i] = new
            n_edits += len(edits)
            changed.append(u)
            if '--dry-run' not in a:
                G.write(u, '\n'.join(lines))
    print('%s: %d declarations in %d units (%d refs)%s' % (mod, n_edits, len(changed), n_refs,
                                                         ' (dry run)' if '--dry-run' in a else ''))
    return 0


if __name__ == '__main__':
    sys.exit(main())
