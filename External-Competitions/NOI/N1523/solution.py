# NOI 2015 "小園丁與老司機" (The Little Gardener and
# the Old Driver) -- exact reference solver.
# State = (current point, set of wished trees). From a
# point, each of the five directions (left, right, up,
# up-left, up-right) leads to the nearest unwished
# tree on that ray, if any. A memoised search over
# states gives the maximum number of wishes and one
# optimal route. An up-direction move belongs to some
# optimal route iff it leaves a state that lies on an
# optimal route and itself achieves the optimum; all
# such segments must be roller-compacted. Rollers are
# chains of these segments (consecutive segments share
# an endpoint), so the minimum number of rollers is
# (#segments - maximum matching) in the bipartite
# graph that links a segment to the segments that can
# follow it. The state space is exponential, so this
# reference solver is exact for small inputs (the
# judge's large inputs need the problem's structural
# algorithm); it reproduces both samples.

import sys
from functools import lru_cache

sys.setrecursionlimit(1000000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    pts = [(0, 0)]
    for i in range(n):
        pts.append((data[1 + 2 * i], data[2 + 2 * i]))
    # moves[u][mask] precomputed on demand
    def moves_from(u, mask):
        x0, y0 = pts[u]
        best = {}
        for t in range(1, n + 1):
            if mask >> (t - 1) & 1:
                continue
            x, y = pts[t]
            dx, dy = x - x0, y - y0
            if dy == 0 and dx < 0:
                d, dist = "L", -dx
            elif dy == 0 and dx > 0:
                d, dist = "R", dx
            elif dx == 0 and dy > 0:
                d, dist = "U", dy
            elif dx == -dy and dy > 0:
                d, dist = "UL", dy
            elif dx == dy and dy > 0:
                d, dist = "UR", dy
            else:
                continue
            if d not in best or dist < best[d][1]:
                best[d] = (t, dist)
        return [(d, t) for d, (t, _) in best.items()]
    @lru_cache(maxsize=None)
    def dp(u, mask):
        best = 0
        for _, t in moves_from(u, mask):
            best = max(best, 1 + dp(t, mask | (1 << (t - 1))))
        return best
    W = dp(0, 0)
    # reconstruct one optimal route
    route = []
    u, mask = 0, 0
    while dp(u, mask) > 0:
        for _, t in moves_from(u, mask):
            if 1 + dp(t, mask | (1 << (t - 1))) == dp(u, mask):
                route.append(t)
                mask |= 1 << (t - 1)
                u = t
                break
    # collect up-segments occurring in some optimal route
    upseg = set()
    from collections import deque
    seen = {(0, 0)}
    dq = deque([(0, 0)])
    while dq:
        u, mask = dq.popleft()
        made = bin(mask).count("1")
        if made + dp(u, mask) != W:
            continue
        for d, t in moves_from(u, mask):
            nmask = mask | (1 << (t - 1))
            if dp(u, mask) == 1 + dp(t, nmask):
                if d in ("U", "UL", "UR"):
                    upseg.add((u, t))
                if (t, nmask) not in seen:
                    seen.add((t, nmask))
                    dq.append((t, nmask))
    segs = list(upseg)
    E = len(segs)
    # maximum matching: segment i (left) -> segment j (right) if head(i) == tail(j)
    adjm = [[] for _ in range(E)]
    for i, (a1, b1) in enumerate(segs):
        for j, (a2, b2) in enumerate(segs):
            if b1 == a2:
                adjm[i].append(j)
    match_r = [-1] * E
    def try_k(i, vis):
        for j in adjm[i]:
            if vis[j]:
                continue
            vis[j] = True
            if match_r[j] == -1 or try_k(match_r[j], vis):
                match_r[j] = i
                return True
        return False
    links = 0
    for i in range(E):
        if try_k(i, [False] * E):
            links += 1
    rollers = E - links
    out = [str(W), " ".join(map(str, route)), str(rollers)]
    sys.stdout.write("\n".join(out) + "\n")

solve()
