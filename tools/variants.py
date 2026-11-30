#!/usr/bin/env python3
"""Look for a plain source form of one function that compiles to the original without its forcing construct.

  python tools/variants.py Source/<unit>.cpp 0x<VA> [--depth 2] [--max 400] [--log FILE] [--dry] [--no-strip]
                                                    [--only swap,decl,temp,global,scope,early,switch,sign,loop,dead]
                                                    [--try FILE]

The function is the one under the unit's `// 0x<VA>` marker. The tool

1. takes the forcing construct out of it: `volatile` qualifiers, `__assume(...)` statements, an if/else whose two
   arms are the same (the arm is kept once), a statement that assigns an lvalue to itself. --no-strip leaves the
   function as it is (to search around a function that has no construct);
2. generates variants of what is left:
     swap    two neighbouring simple statements change places
     decl    `T x = e;` becomes `T x; x = e;`
     temp    a local that is read once is replaced by its initialiser (a temporary that dies early), and a local
             that is read more than once gets a block of its own that ends at its last use
     global  a local that copies a global or a field (`T x = g;`, `T x = p->f;`) is dropped and the global is read
             at every use
     early   if/else against an early return: `if (c) {A; return;} else {B}` loses its else, `if (c) {A; return;} B`
             gains one, a trailing `if (c) {A}` becomes `if (!(c)) return; A` and back, and an if/else swaps its arms
             under the negated test
     switch  `default: break;` is added to a switch that has no default, and removed from one that has it
     sign    one `int` local becomes `unsigned int` or the reverse; one comparison against a literal gets or loses
             the `u` suffix
   first one at a time, then (--depth 2) two together, up to --max tries;
   and one kind that is not in the default set, because what it adds is itself a construct tools/status.py counts
   (an unused computation; see DEAD_ORIGINAL there), so an equal result is a finding to report and not a plain form:
     loop    a counted loop with an empty body (`for (int nK = 0; nK < 4; ++nK) { }`) is put ahead of one statement
             or at the end of one block: the trace of a computation whose only use the original's release build
             compiled out
     dead    the same with an unused local set from a condition (`const bool bUnused = p1 && p2;` on the function's
             first two parameters) in place of the loop
3. compiles each with `env -u TMPDIR WINEDEBUG=-all python tools/build.py --compile-only --files <unit>` and reads
   out/obj/<unit>.json. A variant is equal when every function of the unit is;
4. keeps the first equal variant in the unit's file and stops; if there is none, the file is left as it was.

--try FILE compiles hand-written forms instead of generated ones: FILE holds replacements separated by lines of
`=====`, each either the whole function (from its first line to its closing brace) or pairs `old text`, a line of
`-----`, `new text` (pairs separated by lines of `+++++`) applied to the function as it stands in the unit. They
are tried in order, appended to the same log and counted with the rest. A form may begin with declarations the
function needs (an inline function, say), closed by a line of `#####`: they are put ahead of the `// 0x<VA>` line.

Every try is logged (default out/variants/<unit>_<VA>.log): its number, what was changed, the unit's status and the
functions that differ. The last line says how many forms were tried, so a function that stays unequal comes with
its measurement. --dry lists the variants without compiling.

Exit status: 0 when a variant was kept, 1 when none was equal, 2 on a usage error.
"""
import itertools, json, os, re, subprocess, sys

ROOT = os.getcwd()
ENV = dict(os.environ, WINEDEBUG="-all"); ENV.pop("TMPDIR", None)
KINDS = ("swap", "decl", "temp", "global", "scope", "early", "switch", "sign")
CONTROL = ("if", "for", "while", "do", "switch", "else", "return", "goto", "break", "continue", "case", "default")
TYPE = r"(?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_]\w*(?:\s+const)?"
DECL = re.compile(r"^(?P<lead>(?:\s*//[^\n]*\n)*\s*)(?P<type>" + TYPE + r"(?:\s*\*+\s*(?:const\s+)?|\s+))(?P<name>[A-Za-z_]\w*)\s*=\s*(?P<init>[^;]+);\s*$", re.S)


def opt(a, name, default=None):
    return a[a.index(name) + 1] if name in a else default


# ---- reading the function ------------------------------------------------------------------------------------------

def skip_trivia(t, i):
    """Index of the first character at or after i that is neither white space nor a comment."""
    while i < len(t):
        if t[i].isspace():
            i += 1
        elif t.startswith("//", i):
            j = t.find("\n", i); i = len(t) if j < 0 else j + 1
        elif t.startswith("/*", i):
            j = t.find("*/", i); i = len(t) if j < 0 else j + 2
        else:
            break
    return i


def match(t, i):
    """t[i] opens a bracket: index just past its partner (strings, characters and comments are skipped)."""
    pair = {"(": ")", "{": "}", "[": "]"}
    close, d, j = pair[t[i]], 0, i
    while j < len(t):
        c = t[j]
        if c in "\"'":
            j += 1
            while j < len(t) and t[j] != c:
                j += 2 if t[j] == "\\" else 1
        elif t.startswith("//", j):
            j = t.find("\n", j)
            if j < 0:
                return len(t)
        elif t.startswith("/*", j):
            j = t.find("*/", j) + 1
        elif c == t[i]:
            d += 1
        elif c == close:
            d -= 1
            if not d:
                return j + 1
        j += 1
    return len(t)


def stmt_end(t, i):
    """t[i] starts a statement: index just past it."""
    w = re.match(r"[A-Za-z_]\w*", t[i:])
    word = w.group(0) if w else ""
    if t[i] == "{":
        return match(t, i)
    if word in ("if", "for", "while", "switch"):
        j = skip_trivia(t, i + len(word))
        j = stmt_end(t, skip_trivia(t, match(t, j)))
        if word == "if":
            k = skip_trivia(t, j)
            if re.match(r"else\b", t[k:]):
                return stmt_end(t, skip_trivia(t, k + 4))
        return j
    if word == "do":
        j = stmt_end(t, skip_trivia(t, i + 2))
        j = skip_trivia(t, j)                       # while
        j = match(t, skip_trivia(t, j + 5))
        return t.find(";", j) + 1
    if word in ("case", "default") or re.match(r"[A-Za-z_]\w*\s*:(?!:)", t[i:]):
        j = i
        while j < len(t) and not (t[j] == ":" and t[j + 1:j + 2] != ":" and t[j - 1] != ":"):
            j = match(t, j) if t[j] in "([" else j + 1
        return j + 1
    j = i
    while j < len(t) and t[j] != ";":
        if t[j] in "({[":
            j = match(t, j)
        elif t[j] in "\"'":
            q = t[j]; j += 1
            while j < len(t) and t[j] != q:
                j += 2 if t[j] == "\\" else 1
            j += 1
        else:
            j += 1
    return j + 1


def statements(t, a, b):
    """The statements of t[a:b] (the inside of a block) as (start, code, end): start takes in the comment lines and
    white space ahead of the statement, code is where the statement itself begins."""
    out, i = [], a
    while True:
        c = skip_trivia(t, i)
        if c >= b:
            return out
        e = stmt_end(t, c)
        out.append((i, c, min(e, b)))
        i = e


def blocks(t, a, b):
    """Every block inside t[a:b], outermost first, as (a, b) of its inside."""
    out = [(a, b)]
    i = a
    while i < b:
        c = t[i]
        if c in "\"'":
            i += 1
            while i < b and t[i] != c:
                i += 2 if t[i] == "\\" else 1
        elif t.startswith("//", i):
            i = t.find("\n", i)
            if i < 0:
                break
        elif c == "{":
            e = match(t, i)
            out += blocks(t, i + 1, e - 1)
            i = e - 1
        i += 1
    return out


def word_of(t, c):
    m = re.match(r"[A-Za-z_]\w*", t[c:])
    return m.group(0) if m else ""


def simple(t, s):
    return t[s[1]] != "{" and word_of(t, s[1]) not in CONTROL and not re.match(r"[A-Za-z_]\w*\s*:(?!:)", t[s[1]:s[2]])


def uses(t, name, a, b):
    return [m.start() for m in re.finditer(r"(?<![\w\.>])" + re.escape(name) + r"(?!\w)", t[a:b])]


# ---- the forcing constructs -----------------------------------------------------------------------------------------

def strip_constructs(f):
    """The function without its forcing constructs, and what was taken out."""
    took = []
    g = re.sub(r"\*\s*\(\s*(?:const\s+)?[\w ]+?\bvolatile\s*(?:const\s*)?\*\s*\)\s*&\s*([A-Za-z_]\w*)", r"\1", f)   # *(T volatile*)&x
    g = re.sub(r"\bvolatile\b[ \t]*", "", g)
    if g != f:
        took.append("volatile x%d" % len(re.findall(r"\bvolatile\b", f)))
    f = g
    g = re.sub(r"[ \t]*(?:default\s*:\s*)?__assume\s*\([^;]*\)\s*;[ \t]*\n?", "", f)
    if g != f:
        took.append("__assume x%d" % len(re.findall(r"__assume\s*\(", f)))
    f = g
    while True:                                                    # identical arms: keep one
        hit = None
        for m in re.finditer(r"\bif\s*\(", f):
            k = match(f, m.end() - 1)
            a1 = skip_trivia(f, k); e1 = stmt_end_noelse(f, a1)
            x = skip_trivia(f, e1)
            if not re.match(r"else\b", f[x:]):
                continue
            a2 = skip_trivia(f, x + 4); e2 = stmt_end(f, a2)
            n = lambda s: re.sub(r"\s+", " ", re.sub(r"//[^\n]*", "", s.strip().strip("{}"))).strip()
            if n(f[a1:e1]) and n(f[a1:e1]) == n(f[a2:e2]):
                hit = (m.start(), a1, e1, e2); break
        if not hit:
            break
        s, a1, e1, e2 = hit
        f = f[:s] + f[a1:e1] + f[e2:]
        took.append("identical arms")
    g = re.sub(r"\b[A-Za-z_][\w\.\->\[\]]*\s*\?\s*([A-Za-z_][\w\.\->\[\]\(\) \*]*?)\s*:\s*\1(?=\s*[;,)])", r"\1", f)   # c ? x : x
    if g != f:
        took.append("identical arms (?:)")
    f = g
    g = re.sub(r"(?m)^[ \t]*([A-Za-z_][\w\.\[\]\s\+\-\>]*?)\s*=\s*\1\s*;[ \t]*\n", "", f)
    if g != f:
        took.append("self-assignment")
    return g, took


def stmt_end_noelse(t, i):
    """End of the statement that is an if's first arm (its own else, if it is an if itself, is not ours)."""
    if t[i] == "{":
        return match(t, i)
    return stmt_end(t, i)


# ---- variants --------------------------------------------------------------------------------------------------------
# Each generator yields (description, new function text).

def body_span(f):
    a = f.index("{")
    return a + 1, match(f, a) - 1


def gen_swap(f):
    a, b = body_span(f)
    for (x, y) in blocks(f, a, b):
        st = statements(f, x, y)
        for p, q in zip(st, st[1:]):
            if simple(f, p) and simple(f, q):
                yield ("swap `%s` and `%s`" % (short(f[p[1]:p[2]]), short(f[q[1]:q[2]])),
                       f[:p[0]] + f[q[0]:q[2]] + f[p[0]:p[2]] + f[q[2]:])


def decls(f):
    a, b = body_span(f)
    for (x, y) in blocks(f, a, b):
        st = statements(f, x, y)
        for n, s in enumerate(st):
            m = DECL.match(f[s[0]:s[2]])
            if m and simple(f, s) and m.group("type").split()[0] not in ("return", "delete", "goto", "else", "case"):
                yield (x, y), st, n, s, m


def gen_decl(f):
    for blk, st, n, s, m in decls(f):
        if re.match(r"const\b", m.group("type")) and "*" not in m.group("type"):
            continue
        ind = re.search(r"[ \t]*$", m.group("lead")).group(0)
        yield ("declare `%s` first, assign it after" % m.group("name"),
               f[:s[0]] + "%s%s%s;\n%s%s = %s;" % (m.group("lead"), m.group("type"), m.group("name"), ind,
                                                   m.group("name"), m.group("init").strip()) + f[s[2]:])


def gen_temp(f):
    for (x, y), st, n, s, m in decls(f):
        name, init = m.group("name"), m.group("init").strip()
        u = uses(f, name, s[2], y)
        if len(u) == 1 and not written(f, name, s[2], y):
            p = s[2] + u[0]
            yield ("`%s` is not a local: its one use reads `%s`" % (name, short(init)),
                   f[:s[0]] + f[s[2]:p] + "(" + init + ")" + f[p + len(name):])


def gen_scope(f):
    for (x, y), st, n, s, m in decls(f):
        name = m.group("name")
        last = max([k for k in range(n + 1, len(st)) if uses(f, name, st[k][0], st[k][2])], default=None)
        if last is None or last == len(st) - 1:
            continue
        if any(DECL.match(f[st[k][0]:st[k][2]]) and uses(f, DECL.match(f[st[k][0]:st[k][2]]).group("name"),
                                                         st[last][2], y) for k in range(n + 1, last + 1)):
            continue                                           # another local declared inside is needed later
        ind = re.search(r"[ \t]*$", m.group("lead")).group(0)
        yield ("`%s` gets a block that ends at its last use" % name,
               f[:s[1]] + "{\n" + ind + f[s[1]:st[last][2]] + "\n" + ind + "}" + f[st[last][2]:])


def written(f, name, a, b):
    t = f[a:b]
    return bool(re.search(r"(?<![\w\.>])" + re.escape(name) + r"\s*(?:[-+*/|&^]|<<|>>)?=(?!=)", t)
                or re.search(r"&\s*" + re.escape(name) + r"(?!\w)", t)
                or re.search(r"(?:\+\+|--)\s*" + re.escape(name) + r"(?!\w)|(?<![\w\.>])" + re.escape(name) + r"\s*(?:\+\+|--)", t))


def gen_global(f):
    for (x, y), st, n, s, m in decls(f):
        name, init = m.group("name"), m.group("init").strip()
        if not re.fullmatch(r"[A-Za-z_]\w*(?:(?:->|\.)\w+|\[\w+\])*", init) or re.fullmatch(r"\d\w*", init):
            continue
        u = uses(f, name, s[2], y)
        if len(u) < 2 or written(f, name, s[2], y):
            continue
        t = f[s[2]:y]
        t = re.sub(r"(?<![\w\.>])" + re.escape(name) + r"(?!\w)", init.replace("\\", "\\\\"), t)
        yield ("`%s` is read as `%s` at each of its %d uses" % (name, init, len(u)), f[:s[0]] + t + f[y:])


def gen_early(f):
    a, b = body_span(f)
    void = bool(re.match(r"\s*(?://[^\n]*\n\s*)*(?:static\s+|inline\s+|extern\s+\"C\"\s+)*void\b", f))
    for (x, y) in blocks(f, a, b):
        st = statements(f, x, y)
        for n, s in enumerate(st):
            if word_of(f, s[1]) != "if":
                continue
            c0 = f.index("(", s[1]); c1 = match(f, c0)
            cond = f[c0 + 1:c1 - 1]
            a1 = skip_trivia(f, c1); e1 = stmt_end_noelse(f, a1)
            k = skip_trivia(f, e1)
            has_else = bool(re.match(r"else\b", f[k:s[2]]))
            arm1 = f[a1:e1]
            ends_ret = bool(re.search(r"\breturn\b[^;{}]*;\s*\}?\s*$", arm1))
            ind = re.search(r"[ \t]*$", f[s[0]:s[1]]).group(0)
            if has_else:
                a2 = skip_trivia(f, k + 4); arm2 = f[a2:s[2]]
                if ends_ret:
                    inner = arm2[1:-1].strip("\n") if arm2.startswith("{") else arm2
                    yield ("`if (%s)` returns, so its else is plain code" % short(cond),
                           f[:e1] + "\n" + dedent(inner, ind) + f[s[2]:])
                yield ("`if (%s)` with its arms the other way round" % short(cond),
                       f[:c0] + "(!(" + cond + "))\n" + ind + brace(arm2, ind) + "\n" + ind + "else\n" + ind
                       + brace(arm1, ind) + f[s[2]:])
            else:
                rest = f[s[2]:y]
                if ends_ret and rest.strip() and (x, y) == (a, b):
                    yield ("code after the returning `if (%s)` goes into its else" % short(cond),
                           f[:s[2]] + "\n" + ind + "else\n" + ind + "{" + rest.rstrip() + "\n" + ind + "}\n" + f[y:])
                if n == len(st) - 1 and (x, y) == (a, b) and void and arm1.startswith("{"):
                    yield ("the trailing `if (%s)` returns early when false" % short(cond),
                           f[:s[1]] + "if (!(" + cond + "))\n" + ind + "    return;\n"
                           + dedent(arm1[1:-1].strip("\n"), ind) + f[s[2]:])
                if n < len(st) - 1 and (x, y) == (a, b) and void and re.fullmatch(r"\{?\s*return\s*;\s*\}?", arm1):
                    yield ("the early `if (%s) return;` wraps what follows instead" % short(cond),
                           f[:s[1]] + "if (!(" + cond + "))\n" + ind + "{" + rest.rstrip() + "\n" + ind + "}\n" + f[y:])


def brace(s, ind):
    return s if s.startswith("{") else "{\n" + ind + "    " + s + "\n" + ind + "}"


def dedent(s, ind):
    ls = s.split("\n")
    cut = min([len(l) - len(l.lstrip()) for l in ls if l.strip()] or [0]) - len(ind)
    return "\n".join(l[cut:] if cut > 0 and l.strip() else l for l in ls)


def gen_switch(f):
    for m in re.finditer(r"\bswitch\s*\(", f):
        c1 = match(f, m.end() - 1)
        o = skip_trivia(f, c1)
        if f[o] != "{":
            continue
        e = match(f, o)
        inside = f[o + 1:e - 1]
        ind = re.search(r"(?m)^([ \t]*)(?:case|default)\b", inside)
        ind = ind.group(1) if ind else "    "
        head = short(f[m.start():c1])
        d = re.search(r"[ \t]*default\s*:\s*(?://[^\n]*)?\s*break\s*;[ \t]*\n?", inside)
        if d:
            yield ("`%s` without its `default: break;`" % head, f[:o + 1] + inside[:d.start()] + inside[d.end():] + f[e - 1:])
        elif not re.search(r"\bdefault\s*:", inside):
            yield ("`%s` with `default: break;`" % head,
                   f[:e - 1].rstrip() + "\n" + ind + "default:\n" + ind + "    break;\n" + ind + f[e - 1:])


def gen_sign(f):
    a, b = body_span(f)
    for m in re.finditer(r"(?m)^([ \t]*)(const\s+)?(unsigned\s+int|int)\s+([A-Za-z_]\w*)\s*(=|;)", f[a:b]):
        new = "int" if m.group(3).startswith("unsigned") else "unsigned int"
        s = a + m.start(3)
        yield ("local `%s` is %s" % (m.group(4), new), f[:s] + new + f[a + m.end(3):])
    for m in re.finditer(r"(<=|>=|<|>)\s*(0[xX][0-9A-Fa-f]+|\d+)([uU]?)(?![\w\.])", f[a:b]):
        if f[a + m.start() - 1] in "<>-" or f[a + m.end(1):a + m.end(1) + 1] in "<>=":
            continue                                           # a shift, an arrow or a template bracket
        s, e = a + m.start(2), a + m.end(3)
        lit = m.group(2) + ("" if m.group(3) else "u")
        yield ("compare `%s %s` as `%s %s`" % (m.group(1), m.group(2) + m.group(3), m.group(1), lit), f[:s] + lit + f[e:])


def gen_loop(f):
    a, b = body_span(f)
    loop = "for (int nK = 0; nK < 4; ++nK) { }"
    for (x, y) in blocks(f, a, b):
        if re.search(r"[=,({]\s*\{$", f[:x]):
            continue                                           # an initialiser list, not a block of statements
        st = statements(f, x, y)
        for n, p in enumerate(st):
            if re.match(r"(?:case\b|default\s*:|else\b)", f[p[1]:]):
                continue
            ind = f[f.rfind("\n", 0, p[1]) + 1:p[1]]
            ind = ind if not ind.strip() else ""
            yield ("empty loop before `%s`" % short(f[p[1]:p[2]]), f[:p[1]] + loop + "\n" + ind + f[p[1]:])
        if st:
            yield ("empty loop after `%s`" % short(f[st[-1][1]:st[-1][2]]), f[:st[-1][2]] + "\n" + loop + f[st[-1][2]:])


def gen_dead(f):
    """Like gen_loop with an unused local set from a condition on the function's first two parameters."""
    a, b = body_span(f)
    names = [m.group(1) for m in re.finditer(r"([A-Za-z_]\w*)\s*(?:,|$)", f[f.index("(") + 1:f.rindex(")", 0, a)])]
    if len(names) < 2:
        return
    dead = "const bool bUnused = %s && %s;" % (names[0], names[1])
    for d, g in gen_loop(f):
        yield d.replace("empty loop", "unused local"), g.replace("for (int nK = 0; nK < 4; ++nK) { }", dead)


GEN = {"loop": gen_loop, "dead": gen_dead, "swap": gen_swap, "decl": gen_decl, "temp": gen_temp, "global": gen_global, "scope": gen_scope,
       "early": gen_early, "switch": gen_switch, "sign": gen_sign}


def short(s, n=44):
    s = re.sub(r"\s+", " ", re.sub(r"//[^\n]*", "", s)).strip()
    return s if len(s) <= n else s[:n - 3] + "..."


def single(f, kinds):
    seen = {f}
    for k in kinds:
        try:
            got = list(GEN[k](f))
        except (ValueError, IndexError):
            got = []                                           # a shape the reader does not follow: no variant
        for d, g in got:
            if g not in seen:
                seen.add(g)
                yield k + ": " + d, g


def variants(f, kinds, depth, limit):
    """Stripped function first, then every single change, then pairs (the second change is generated on the result of
    the first, so it sees the new text)."""
    yield "the construct removed, nothing else", f
    n, seen, first = 1, {f}, []
    for d, g in single(f, kinds):
        if n >= limit:
            return
        seen.add(g); first.append((d, g)); n += 1
        yield d, g
    if depth < 2:
        return
    for d1, g1 in first:
        for d2, g2 in single(g1, kinds):
            if n >= limit:
                return
            if g2 not in seen:
                seen.add(g2); n += 1
                yield d1 + " + " + d2, g2


def hand_written(fn, path, forms=None, first=1):
    """The forms of a --try file as (description, function text or (text ahead of the marker, function text))."""
    if forms is None:
        forms = re.split(r"(?m)^=====[ \t]*\n", open(path, encoding="utf-8").read().replace("\r\n", "\n"))
    for n, form in enumerate(forms, first):
        if not form.strip():
            continue
        pre = ""
        if re.search(r"(?m)^#####[ \t]*$", form):
            pre, form = re.split(r"(?m)^#####[ \t]*\n", form, maxsplit=1)
            for d, g in hand_written(fn, None, [form], n):
                yield d + " (with %d lines ahead of the function)" % pre.count("\n"), (pre, g)
            continue
        if not re.search(r"(?m)^-----[ \t]*$", form):
            yield "hand-written form %d: %s" % (n, short(form, 60)), form.rstrip("\n")
            continue
        g, what = fn, []
        for pair in re.split(r"(?m)^\+\+\+\+\+[ \t]*\n", form):
            old, new = re.split(r"(?m)^-----[ \t]*\n", pair + ("" if pair.endswith("\n") else "\n"), maxsplit=1)
            old, new = old.strip("\n"), new.strip("\n")
            if g.count(old) != 1:
                what = ["`%s` is in the function %d times, not once" % (short(old), g.count(old))]; g = None
                break
            g = g.replace(old, new); what.append("`%s` for `%s`" % (short(new, 50), short(old, 30)))
        if g is None:
            print("form %d skipped: %s" % (n, what[0]))
            continue
        yield "hand-written form %d: %s" % (n, "; ".join(what)), g


# ---- building ------------------------------------------------------------------------------------------------------

def build(unit):
    subprocess.run([sys.executable, "tools/build.py", "--compile-only", "--files", unit], cwd=ROOT, env=ENV,
                   capture_output=True, text=True)
    p = os.path.join(ROOT, "out", "obj", os.path.splitext(unit)[0].replace("/", "_") + ".json")
    try:
        j = json.load(open(p))
    except (OSError, ValueError):
        return "NO_RESULT", []
    return j.get("status", "?"), [x["va"] for x in j.get("functions", []) if not x.get("equal")]


def main(a):
    pos = [x for i, x in enumerate(a) if not x.startswith("--") and (i == 0 or a[i - 1] not in
                                                                    ("--depth", "--max", "--log", "--only", "--try"))]
    if len(pos) != 2:
        print(__doc__.split("\n\n")[1]); return 2
    unit, va = pos[0], "0x%08X" % int(pos[1], 16)
    depth, limit = int(opt(a, "--depth", "2")), int(opt(a, "--max", "400"))
    kinds = [k for k in (opt(a, "--only") or ",".join(KINDS)).split(",") if k in GEN]
    path = os.path.join(ROOT, unit)
    text = open(path, encoding="latin-1", newline="").read()
    nl = "\r\n" if "\r\n" in text else "\n"
    t = text.replace("\r\n", "\n")
    m = re.search(r"(?m)^// " + va + r"[ \t]*\n", t, re.I)
    if not m:
        print("no `// %s` marker in %s" % (va, unit)); return 2
    o = t.index("{", m.end()); e = match(t, o)
    fn = t[m.end():e]
    base, took = (fn, []) if "--no-strip" in a else strip_constructs(fn)
    if not took and "--no-strip" not in a and not opt(a, "--try"):
        print("%s %s: no forcing construct found in the function" % (unit, va)); return 2
    log = opt(a, "--log") or os.path.join("out", "variants", "%s_%s.log" % (os.path.splitext(unit)[0].replace("/", "_"), va))
    os.makedirs(os.path.dirname(os.path.join(ROOT, log)) or ".", exist_ok=True)
    lf = open(os.path.join(ROOT, log), "a" if opt(a, "--try") else "w", encoding="utf-8")

    def say(s):
        print(s, flush=True); lf.write(s + "\n"); lf.flush()

    say("%s %s: removed %s" % (unit, va, ", ".join(took) or "nothing (--no-strip)"))
    def put(g):
        pre, g = g if isinstance(g, tuple) else ("", g)
        open(path, "w", encoding="latin-1", newline="").write((t[:m.start()] + pre + t[m.start():m.end()] + g + t[e:]).replace("\n", nl))
    tried = errors = 0
    source = hand_written(fn, opt(a, "--try")) if opt(a, "--try") else variants(base, kinds, depth, limit)
    try:
        for d, g in source:
            tried += 1
            if "--dry" in a:
                say("%4d  %s" % (tried, d)); continue
            put(g)
            status, bad = build(unit)
            errors += status == "COMPILE_ERROR"
            say("%4d  %-15s %s%s" % (tried, status, d, "  [" + " ".join(bad[:6]) + "]" if bad else ""))
            if status == "EQUAL":
                say("kept variant %d of %s %s after %d tries: %s" % (tried, unit, va, tried, d))
                return 0
    except KeyboardInterrupt:
        say("interrupted")
    open(path, "w", encoding="latin-1", newline="").write(text)
    say("no variant of %s %s is equal: %d forms tried (%d did not compile); the file is as it was" % (unit, va, tried, errors))
    return 1


def _stop(*_):
    raise KeyboardInterrupt


if __name__ == "__main__":
    import signal
    signal.signal(signal.SIGTERM, _stop)                           # a timeout restores the unit like Ctrl-C does
    sys.exit(main(sys.argv[1:]))
