# Project of Migration (output-only).
# Assign each of N groups a distinct area among L
# points in the plane (no three collinear) to
# minimise the number of crossing track pairs.
# This program reads one instance in the task's
# input format and prints an assignment (one area
# number per group) found by greedy placement
# followed by local search: repeatedly move one
# group to a free area, or swap two groups' areas,
# whenever the total crossing count drops.
# Crossings are counted exactly with orientation
# tests; moves are scored by the delta on incident
# edges only.

import sys

def orient(p, q, r):
    return (q[0] - p[0]) * (r[1] - p[1]) - (q[1] - p[1]) * (r[0] - p[0])

def crosses(p1, p2, p3, p4):
    d1 = orient(p3, p4, p1)
    d2 = orient(p3, p4, p2)
    d3 = orient(p1, p2, p3)
    d4 = orient(p1, p2, p4)
    return ((d1 > 0) != (d2 > 0)) and ((d3 > 0) != (d4 > 0))

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N, M = next(it), next(it)
    edges = []
    adj = [[] for _ in range(N)]
    for _ in range(M):
        a, b = next(it) - 1, next(it) - 1
        edges.append((a, b))
        adj[a].append(b)
        adj[b].append(a)
    L = next(it)
    pts = [(next(it), next(it)) for _ in range(L)]
    # crossing matrix between area pairs for each pair of edges is
    # recomputed on demand; precompute segment crossing by area pair
    # pairs: cross_area[(p, q, r, s)] too big; compute per check.
    def edge_cross(e1, e2, pos):
        a, b = e1
        c, d = e2
        if len({a, b, c, d}) < 4:
            return False
        return crosses(pts[pos[a]], pts[pos[b]], pts[pos[c]], pts[pos[d]])
    def total_crossings(pos):
        tot = 0
        for i in range(M):
            for j in range(i + 1, M):
                if edge_cross(edges[i], edges[j], pos):
                    tot += 1
        return tot
    def crossings_at(group, area, pos):
        # crossings among edges incident to `group` if it sat at `area`
        old = pos[group]
        pos[group] = area
        tot = 0
        inc = [e for e in edges if group in e]
        for e1 in inc:
            for e2 in edges:
                if e2 is e1 or e2 in inc and edges.index(e2) < edges.index(e1):
                    continue
                if edge_cross(e1, e2, pos):
                    tot += 1
        pos[group] = old
        return tot
    # greedy: high-degree groups first, best free area
    order = sorted(range(N), key=lambda g: -len(adj[g]))
    pos = [-1] * N
    used = [False] * L
    for g in order:
        best_area, best_cost = -1, None
        for a in range(L):
            if used[a]:
                continue
            pos[g] = a
            cost = 0
            for e1 in edges:
                if g not in e1:
                    continue
                u, v = e1
                if pos[u] == -1 or pos[v] == -1:
                    continue
                for e2 in edges:
                    if e2 is e1:
                        continue
                    c, d = e2
                    if pos[c] == -1 or pos[d] == -1:
                        continue
                    if edge_cross(e1, e2, pos):
                        cost += 1
            pos[g] = -1
            cost //= 2  # each crossing counted twice (once per endpoint order)
            if best_cost is None or cost < best_cost:
                best_cost, best_area = cost, a
        pos[g] = best_area
        used[best_area] = True
    cur = total_crossings(pos)
    # local search: single moves to free areas, then swaps
    improved = True
    rounds = 0
    while improved and rounds < 200:
        improved = False
        rounds += 1
        free = [a for a in range(L) if a not in pos]
        for g in range(N):
            for a in free:
                old = pos[g]
                pos[g] = a
                new = total_crossings(pos)
                if new < cur:
                    cur = new
                    free.append(old)
                    free.remove(a)
                    improved = True
                    break
                pos[g] = old
        for g1 in range(N):
            for g2 in range(g1 + 1, N):
                pos[g1], pos[g2] = pos[g2], pos[g1]
                new = total_crossings(pos)
                if new < cur:
                    cur = new
                    improved = True
                else:
                    pos[g1], pos[g2] = pos[g2], pos[g1]
    sys.stdout.write("\n".join(str(p + 1) for p in pos) + "\n")

solve()
