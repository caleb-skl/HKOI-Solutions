# IOI 2009 "Archery" (HKOI version).
# The page's stated objective ("end up on target 1 after R
# rounds") is impossible on its own sample 1 -- see the
# README for the analysis. The archived rule, which
# reproduces both samples and sample 1's explanatory note,
# is: minimise your target after R rounds; among insertion
# positions achieving that, take the one with the largest
# starting target.
# Method: exact simulation of the tournament for each of
# the 2N insertion positions, with full-state cycle
# detection to jump ahead to round R (the configuration is
# deterministic, so once a configuration repeats the
# trajectory is periodic). This is a reference
# implementation: worst-case running time is far above the
# stated limits for N = 200,000.

import sys

def final_and_start(N, R, S0, others, pos):
    line = others[:pos] + [S0] + others[pos:]
    pairs = [(line[2 * t], line[2 * t + 1]) for t in range(N)]
    def my_target(prs):
        for t, (a, b) in enumerate(prs):
            if a == S0 or b == S0:
                return t + 1
    if N == 1:
        return 1, 1
    traj = [my_target(pairs)]
    seen = {}
    r = 0
    while True:
        if r == R:
            return traj[R], traj[0]
        key = tuple((min(a, b), max(a, b)) for a, b in pairs)
        if key in seen:
            s = seen[key]
            period = r - s
            return traj[s + (R - s) % period], traj[0]
        seen[key] = r
        w = [min(a, b) for a, b in pairs]
        l = [max(a, b) for a, b in pairs]
        new = [None] * N
        new[0] = (w[0], w[1])
        for t in range(1, N - 1):
            new[t] = (l[t], w[t + 1])
        new[N - 1] = (l[N - 1], l[0])
        pairs = new
        r += 1
        traj.append(my_target(pairs))

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    N, R = data[0], data[1]
    ranks = data[2:2 + 2 * N]
    S0 = ranks[0]
    others = ranks[1:]
    best = None
    for pos in range(2 * N):
        fin, start = final_and_start(N, R, S0, others, pos)
        cand = (fin, -start)
        if best is None or cand < best[0]:
            best = (cand, start)
    print(best[1])

solve()
