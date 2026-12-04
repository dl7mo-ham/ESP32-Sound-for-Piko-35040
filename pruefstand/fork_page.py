# Projektlokale Erweiterung des Pruefstands: HTML/JS aus C++-Konstanten.
#
# Die Firmware setzt ihre Webseite aus mehreren angrenzenden C-Strings und
# HTML-Makros zusammen (z. B. RCSOUND_HTML + REED_TAB_HTML + RCSOUND_HTML).
# Ausserdem haengen einzelne Teile von Board-Makros (#if) ab. Dieses Modul
# liest solche Konstanten je Variante aus, ohne die Upstream-Datei build.py
# mit forkspezifischem Code zu fuellen.
import re

from luaparse import pp_eval


def raw_script(text, var, defines):
    """Verkettete Rohstrings einer JS-Konstante, #if-Bloecke je Variante."""
    lines, stack, active = [], [], True
    defs = dict(defines or {})
    for line in text.split('\n'):
        m = re.match(r'#\s*(\w+)\s*(.*)', line.strip())
        if m:
            d, rest = m.group(1), m.group(2).strip()
            if d in ('if', 'ifdef', 'ifndef'):
                if d == 'ifdef': cond = rest.split()[0] in defs
                elif d == 'ifndef': cond = rest.split()[0] not in defs
                else: cond = pp_eval(rest, defs)
                stack.append((active, cond)); active = active and cond
            elif d == 'elif':
                par, taken = stack[-1]
                cond = (not taken) and pp_eval(rest, defs)
                stack[-1] = (par, taken or cond); active = par and cond
            elif d == 'else':
                par, taken = stack[-1]; active = par and not taken; stack[-1] = (par, True)
            elif d == 'endif':
                active = stack.pop()[0]
            elif d == 'define' and active:
                mm = re.match(r'(\w+)(\([^)]*\))?\s*(.*)', rest)
                if mm and not mm.group(2): defs.setdefault(mm.group(1), mm.group(3).strip())
            lines.append('')
            continue
        if active: lines.append(line)
    text = '\n'.join(lines)
    pos = text.index(var)
    out, pat = [], re.compile(r'R"([^(\s]*)\(', re.S)
    while True:
        m = pat.search(text, pos)
        if not m: break
        semi = text.find(';', pos)
        if semi >= 0 and semi < m.start(): break
        d = m.group(1); a = m.end(); b = text.index(')' + d + '"', a)
        out.append(text[a:b]); pos = b + len(d) + 2
        p = pos
        while p < len(text) and text[p].isspace(): p += 1
        if text[p:p + 1] == ';': break
    return ''.join(out)


def c_defines(text, defines):
    """Aktive #define-Bloecke einer Datei (NAME -> Rumpf, #if je Variante)."""
    defs, macros = dict(defines or {}), {}
    lines, stack, active, i = text.split('\n'), [], True, 0
    while i < len(lines):
        m = re.match(r'^\s*#\s*(\w+)\s*(.*)$', lines[i])
        if not m:
            i += 1
            continue
        d, rest = m.group(1), m.group(2).strip()
        if d in ('if', 'ifdef', 'ifndef'):
            if d == 'ifdef': cond = rest.split()[0] in defs
            elif d == 'ifndef': cond = rest.split()[0] not in defs
            else: cond = pp_eval(rest, defs)
            stack.append((active, cond)); active = active and cond
        elif d == 'elif':
            par, taken = stack[-1]
            cond = (not taken) and pp_eval(rest, defs)
            stack[-1] = (par, taken or cond); active = par and cond
        elif d == 'else':
            par, taken = stack[-1]; active = par and not taken; stack[-1] = (par, True)
        elif d == 'endif':
            active = stack.pop()[0]
        elif d == 'define' and active:
            mm = re.match(r'([A-Za-z_]\w*)(\([^)]*\))?\s*(.*)', rest)
            if mm and not mm.group(2):
                body = mm.group(3)
                while body.rstrip().endswith('\\') and i + 1 < len(lines):
                    body = body.rstrip()[:-1] + '\n' + lines[i + 1]
                    i += 1
                macros[mm.group(1)] = body
        i += 1
    return macros


def c_unescape(s):
    out, i = [], 0
    simple = {'n': '\n', 'r': '\r', 't': '\t', '\\': '\\', '"': '"', "'": "'", '?': '?'}
    while i < len(s):
        c = s[i]
        if c != '\\' or i + 1 >= len(s):
            out.append(c); i += 1; continue
        n = s[i + 1]
        if n in simple:
            out.append(simple[n]); i += 2
        elif n == 'x' and re.match(r'[0-9A-Fa-f]{1,2}', s[i + 2:i + 4]):
            mm = re.match(r'[0-9A-Fa-f]{1,2}', s[i + 2:i + 4])
            out.append(chr(int(mm.group(0), 16))); i += 2 + len(mm.group(0))
        elif n in '01234567':
            mm = re.match(r'[0-7]{1,3}', s[i + 1:i + 4])
            out.append(chr(int(mm.group(0), 8))); i += 1 + len(mm.group(0))
        else:
            out.append(n); i += 2
    return ''.join(out)


def c_string(expr, macros, seen=None):
    """C-Zeichenketten/Rohstrings eines Ausdrucks, Makros rekursiv ersetzt."""
    out, i, seen = [], 0, set(seen or ())
    while i < len(expr):
        c = expr[i]
        if c == ';':
            break
        if expr.startswith('//', i):
            j = expr.find('\n', i); i = len(expr) if j < 0 else j; continue
        if expr.startswith('/*', i):
            j = expr.find('*/', i + 2); i = len(expr) if j < 0 else j + 2; continue
        if c == 'R' and expr.startswith('R"', i):
            mm = re.compile(r'R"([^(\s]*)\(', re.S).match(expr, i)
            if mm:
                d = mm.group(1); a = mm.end()
                b = expr.index(')' + d + '"', a)
                out.append(expr[a:b]); i = b + len(d) + 2; continue
        if c == '"':
            i += 1; s = []
            while i < len(expr):
                if expr[i] == '\\' and i + 1 < len(expr):
                    s.append(expr[i:i + 2]); i += 2; continue
                if expr[i] == '"':
                    i += 1; break
                s.append(expr[i]); i += 1
            out.append(c_unescape(''.join(s))); continue
        if c.isalpha() or c == '_':
            mm = re.match(r'[A-Za-z_]\w*', expr[i:])
            name = mm.group(0); i += len(name)
            if name in macros and name not in seen:
                out.append(c_string(macros[name], macros, seen | {name}))
            continue
        i += 1
    return ''.join(out)


def page_html(text, var, macro_texts, defines):
    """HTML aus einer C++-Variable mit angrenzenden Makro-Fragmenten."""
    macros = {}
    for t in macro_texts:
        macros.update(c_defines(t, defines))
    mm = re.search(r'\b' + re.escape(var) + r'\s*(\[[^\]]*\])?\s*(?:PROGMEM\s*)?=', text)
    if not mm:
        raise ValueError('HTML-Variable %s nicht gefunden' % var)
    return c_string(text[mm.end():], macros)
