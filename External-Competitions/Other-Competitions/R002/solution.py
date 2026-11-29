# Power Strings: largest n with s = a^n.
# With pi the KMP prefix function, L - pi[L-1] is
# the smallest period; n = L / period if it divides
# L, else 1.

import sys

def max_power(s):
    L = len(s)
    if L == 0:
        return 0
    pi = [0] * L
    for i in range(1, L):
        j = pi[i - 1]
        while j > 0 and s[i] != s[j]:
            j = pi[j - 1]
        if s[i] == s[j]:
            j += 1
        pi[i] = j
    p = L - pi[L - 1]
    return L // p if L % p == 0 else 1

def solve():
    raw = sys.stdin.buffer.read().split(b"\n")
    if not raw:
        return
    t = int(raw[0].strip())
    out = []
    for line in raw[1:1 + t]:
        s = line.rstrip(b"\r").decode("latin-1")
        out.append(str(max_power(s)))
    sys.stdout.write("\n".join(out) + "\n")

solve()
