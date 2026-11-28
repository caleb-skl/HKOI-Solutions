import sys

# IOI 2016 "Aliens" (HKOI version). A photograph is a square whose
# opposite corners lie on the main diagonal, i.e. it is determined by
# an interval [a, b]: it covers the cells (s, t) with a <= s, t <= b.
# A point in cell (r, c) is covered iff the photo's interval contains
# [min(r, c), max(r, c)]. So each point gives an interval that must be
# contained in some photo's interval; with at most K photos, minimise
# the number of distinct covered cells (overlaps counted once).
#
# Intervals contained in another interval are redundant. The rest,
# sorted by left end, have increasing right ends. In an optimal
# solution every photo is tight (its ends are the left end of its
# first interval and the right end of its last), and consecutive
# photos [*, r_j] and [l_{j+1}, *] overlap in (r_j - l_{j+1} + 1)^2
# cells when that is positive. This gives the DP below. (For the
# largest constraints the same DP is usually evaluated with the
# "Aliens trick" parametric search; this version is the direct
# O(K n^2) dynamic program.)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); m = next(it); K = next(it)
    cells = set()
    for _ in range(n):
        r = next(it); c = next(it)
        cells.add((min(r, c), max(r, c)))
    iv = sorted(cells)
    # drop intervals contained in another: scan by l asc, r desc;
    # keep an interval only if its r exceeds every earlier r
    filt = []
    maxr = -1
    for l, r in sorted(iv, key=lambda p: (p[0], -p[1])):
        if r > maxr:
            filt.append((l, r))
            maxr = r
    iv = filt
    n = len(iv)
    if n == 0:
        print(0)
        return
    L = [0] + [l for l, _ in iv]
    Rr = [-1] + [r for _, r in iv]
    INF = float("inf")
    K = min(K, n)
    prev = [INF] * (n + 1)
    prev[0] = 0
    ans = INF
    for k in range(1, K + 1):
        cur = [INF] * (n + 1)
        for i in range(1, n + 1):
            best = INF
            for j in range(k - 1, i):
                if prev[j] == INF:
                    continue
                size = (Rr[i] - L[j + 1] + 1) ** 2
                ov = Rr[j] - L[j + 1] + 1
                if ov > 0:
                    size -= ov * ov
                v = prev[j] + size
                if v < best:
                    best = v
            cur[i] = best
        prev = cur
        if prev[n] < ans:
            ans = prev[n]
    print(ans)

solve()
