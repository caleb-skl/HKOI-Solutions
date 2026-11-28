# IOI 2002 "Utopia Divided".
# Pair up the 2N code numbers and order/sign them so
# that the running position after step i lies strictly
# inside quadrant d_i (the printed pair IS the signed
# move, as the page's samples confirm).
# Construction: depth-first search over the steps in
# which each step's pair is drawn from the W smallest
# remaining numbers (W = 5), trying moves in order of
# increasing resulting |x| + |y|; failed states are
# memoised. If the windowed search fails it is retried
# with W = 9 and finally with no window, so a reported
# "0" is exact. Verified against exhaustive search on
# all small instances (see README).

import sys
from functools import lru_cache

sys.setrecursionlimit(1000000)
QUAD = {1: (1, 1), 2: (-1, 1), 3: (-1, -1), 4: (1, -1)}

def construct(nums, ds, W):
    N = len(ds)
    @lru_cache(maxsize=None)
    def dfs(rem, x, y):
        i = N - len(rem) // 2
        if i == N:
            return ()
        sx, sy = QUAD[ds[i]]
        cand = rem[:W] if W else rem
        options = []
        for ai in range(len(cand)):
            for bi in range(len(cand)):
                if ai == bi:
                    continue
                a, b = cand[ai], cand[bi]
                for sgnx in (1, -1):
                    nx = x + sgnx * a
                    if nx == 0 or (nx > 0) != (sx > 0):
                        continue
                    for sgny in (1, -1):
                        ny = y + sgny * b
                        if ny == 0 or (ny > 0) != (sy > 0):
                            continue
                        options.append((abs(nx) + abs(ny),
                                        max(abs(nx), abs(ny)),
                                        a, b, sgnx * a, sgny * b, nx, ny))
        options.sort()
        for (_, _, a, b, dx, dy, nx, ny) in options:
            newrem = tuple(v for v in rem if v != a and v != b)
            rest = dfs(newrem, nx, ny)
            if rest is not None:
                return ((dx, dy),) + rest
        return None
    return dfs(tuple(sorted(nums)), 0, 0)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    N = data[0]
    nums = data[1:1 + 2 * N]
    ds = data[1 + 2 * N:1 + 3 * N]
    res = None
    for W in (5, 9, 0):
        res = construct(nums, ds, W)
        if res is not None:
            break
    if res is None:
        print(0)
        return
    sys.stdout.write("\n".join(f"{a} {b}" for a, b in res) + "\n")

solve()
