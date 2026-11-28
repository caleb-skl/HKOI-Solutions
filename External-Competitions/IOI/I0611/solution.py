# IOI 2006 "Deciphering the Mayan Writing".
# Count length-g windows of S that are permutations of W:
# sliding window over the 52 possible glyphs with a counter
# of how many glyph counts currently match W's.

import sys

def solve():
    lines = sys.stdin.read().splitlines()
    if len(lines) < 3:
        return
    g, n = map(int, lines[0].split())
    W = lines[1].strip()
    S = lines[2].strip()
    def idx(ch):
        o = ord(ch)
        return o - 97 if o >= 97 else o - 65 + 26
    need = [0] * 52
    for ch in W:
        need[idx(ch)] += 1
    have = [0] * 52
    match = sum(1 for c in need if c == 0)
    ans = 0
    for i, ch in enumerate(S):
        j = idx(ch)
        have[j] += 1
        if have[j] == need[j]:
            match += 1
        elif have[j] == need[j] + 1:
            match -= 1
        if i >= g:
            j = idx(S[i - g])
            have[j] -= 1
            if have[j] == need[j]:
                match += 1
            elif have[j] == need[j] - 1:
                match -= 1
        if i >= g - 1 and match == 52:
            ans += 1
    print(ans)

solve()
