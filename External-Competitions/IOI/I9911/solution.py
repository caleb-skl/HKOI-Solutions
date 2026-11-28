# IOI 1999 "Little Shop of Flowers".
# dp over bunches placed into strictly increasing vases;
# among all maximum-value placements the page asks for
# the one with the smallest vase numbers, obtained by
# computing best suffix values and then choosing, bunch
# by bunch, the smallest vase that still allows the
# optimum to be reached.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    F, V = data[0], data[1]
    A = []
    idx = 2
    for i in range(F):
        A.append(data[idx:idx + V])
        idx += V
    NEG = float("-inf")
    # suf[i][j] = best total for bunches i..F-1 with bunch i in vase j (0-based)
    suf = [[NEG] * V for _ in range(F)]
    for j in range(V):
        suf[F - 1][j] = A[F - 1][j]
    for i in range(F - 2, -1, -1):
        best = NEG
        nxt = [NEG] * (V + 1)
        for j in range(V - 1, -1, -1):
            nxt[j] = best
            if suf[i + 1][j] > best:
                best = suf[i + 1][j]
        for j in range(V):
            if nxt[j] != NEG:
                suf[i][j] = A[i][j] + nxt[j]
    total = max(suf[0])
    # lexicographically smallest placement achieving total
    res = []
    prev = -1
    remaining = total
    for i in range(F):
        for j in range(prev + 1, V):
            if suf[i][j] == remaining:
                res.append(j + 1)
                remaining -= A[i][j]
                prev = j
                break
    sys.stdout.write(f"{total}\n" + " ".join(map(str, res)) + "\n")

solve()
