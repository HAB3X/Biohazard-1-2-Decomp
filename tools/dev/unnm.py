"""unnm.py file.c func: remove the #ifdef NON_MATCHING / #if 1 wrapper around func's definition."""
import re, sys
p, fn = sys.argv[1:3]
s = open(p).read()
# A definition starts at column 0 with a type and no '=' or '(' before the name (so a call such as
# 'if (fn(x)) {' or a different function's header can't match).
m = re.search(r'^[A-Za-z_][^\n;=(]*\b' + fn + r'\([^;{]*\)\s*\{', s, re.M)
assert m, f'no definition of {fn} in {p}'
d = m.start()
w = s.rfind('\n#', 0, d) + 1
line_end = s.index('\n', w)
assert s[w:line_end].startswith('#if'), s[w:line_end]
e = s.index('\n#endif\n', d)
s = s[:w] + s[line_end + 1:e + 1] + s[e + len('\n#endif\n'):]
open(p, 'w').write(s)
print('unwrapped', fn)
