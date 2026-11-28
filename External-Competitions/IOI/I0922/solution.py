# IOI 2009 "Mecho" (HKOI version).
# Reading of the page that its two samples force (see the
# README for the full discussion): the bees start from the
# honey squares 'H' at time 0 and spread one square per
# minute through non-tree squares. Mecho waits W minutes at
# 'M', then moves S squares per minute; he may enter a
# square in the same minute the bees reach it, and home 'D'
# is safe. He must leave M before the bees reach it.
# For a fixed W, a route is safe iff every square x on it
# (except D) is entered at step k with k + S*W <= S*bh(x),
# where bh(x) is the bees' arrival minute at x; since only
# the arrival step matters, a BFS that only steps onto
# squares whose deadline k + S*W <= S*bh(x) holds decides
# feasibility, and feasibility is monotone in W, so binary
# search gives the maximum W (-1 if even W = 0 fails).

import sys
from collections import deque

def bfs_dist(grid, n, sources):
    dist = [[-1] * n for _ in range(n)]
    dq = deque()
    for r, c in sources:
        dist[r][c] = 0
        dq.append((r, c))
    while dq:
        r, c = dq.popleft()
        for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            nr, nc = r + dr, c + dc
            if 0 <= nr < n and 0 <= nc < n and dist[nr][nc] < 0 \
                    and grid[nr][nc] != "T":
                dist[nr][nc] = dist[r][c] + 1
                dq.append((nr, nc))
    return dist

def solve():
    lines = sys.stdin.read().splitlines()
    if not lines:
        return
    head = lines[0].split()
    n, S = int(head[0]), int(head[1])
    grid = [list(lines[1 + i].strip()) for i in range(n)]
    start = home = None
    hives = []
    for r in range(n):
        for c in range(n):
            ch = grid[r][c]
            if ch == "M":
                start = (r, c)
            elif ch == "D":
                home = (r, c)
            elif ch == "H":
                hives.append((r, c))
    bh = bfs_dist(grid, n, hives)

    def feasible(W):
        b0 = bh[start[0]][start[1]]
        if b0 >= 0 and W > b0:
            return False
        dist = [[-1] * n for _ in range(n)]
        dist[start[0]][start[1]] = 0
        dq = deque([start])
        while dq:
            r, c = dq.popleft()
            if (r, c) == home:
                return True
            for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                nr, nc = r + dr, c + dc
                if 0 <= nr < n and 0 <= nc < n and dist[nr][nc] < 0 \
                        and grid[nr][nc] != "T":
                    k = dist[r][c] + 1
                    b = bh[nr][nc]
                    if (nr, nc) == home or b < 0 \
                            or k + S * W <= S * b:
                        dist[nr][nc] = k
                        dq.append((nr, nc))
        return dist[home[0]][home[1]] >= 0

    if not feasible(0):
        print(-1)
        return
    hi = 2_000_000_000 + n * n
    lo = 0
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if feasible(mid):
            lo = mid
        else:
            hi = mid - 1
    print(lo)

solve()
