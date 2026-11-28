# IOI 2009 "Raisins" (HKOI version).
# Cutting a rectangle costs the sum of its raisins, plus the
# optimal costs of the two pieces. A single piece costs 0.
# Memoised DP over all subrectangles with 2D prefix sums.

import sys
sys.setrecursionlimit(10000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    vals = data[2:]
    a = [vals[i * m:(i + 1) * m] for i in range(n)]
    ps = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(n):
        row = 0
        for j in range(m):
            row += a[i][j]
            ps[i + 1][j + 1] = ps[i][j + 1] + row
    def rect_sum(r1, c1, r2, c2):  # inclusive-exclusive
        return (ps[r2][c2] - ps[r1][c2] - ps[r2][c1] + ps[r1][c1])
    from functools import lru_cache
    @lru_cache(maxsize=None)
    def cost(r1, c1, r2, c2):
        if r2 - r1 == 1 and c2 - c1 == 1:
            return 0
        s = rect_sum(r1, c1, r2, c2)
        best = None
        for r in range(r1 + 1, r2):
            v = cost(r1, c1, r, c2) + cost(r, c1, r2, c2)
            if best is None or v < best:
                best = v
        for c in range(c1 + 1, c2):
            v = cost(r1, c1, r2, c) + cost(r1, c, r2, c2)
            if best is None or v < best:
                best = v
        return s + best
    print(cost(0, 0, n, m))

solve()
