# IOI 2000 "Walls".
# The great walls are the edges between consecutive towns
# on a region's border list; each wall is shared by exactly
# the (one or two) regions listing it. In the dual graph
# (regions as nodes, walls as edges), a member living in
# town t reaches every region on whose border t lies with
# 0 crossings, and each further wall crossed moves to an
# adjacent region. So the member's crossing number for a
# meeting region is the dual distance from the set of
# regions incident to t. BFS from that set per member,
# sum the distances over all members for every region,
# and print the minimum sum.

import sys
from collections import deque

def solve():
    data = sys.stdin.read().split("\n")
    nums = []
    # tokenise carefully: input is line-structured but integers suffice
    toks = []
    for ln in data:
        toks.extend(ln.split())
    it = iter(toks)
    try:
        M = int(next(it))
    except StopIteration:
        return
    N = int(next(it))
    L = int(next(it))
    members = [int(next(it)) for _ in range(L)]
    regions = []
    wall_regions = {}
    for r in range(M):
        cnt = int(next(it))
        towns = [int(next(it)) for _ in range(cnt)]
        regions.append(towns)
        for i in range(cnt):
            a = towns[i]
            b = towns[(i + 1) % cnt]
            key = (min(a, b), max(a, b))
            wall_regions.setdefault(key, []).append(r)
    dual = [set() for _ in range(M)]
    for key, rs in wall_regions.items():
        u = rs[0]
        for v in rs[1:]:
            if v != u:
                dual[u].add(v)
                dual[v].add(u)
    town_regions = {}
    for r, towns in enumerate(regions):
        for t in towns:
            town_regions.setdefault(t, []).append(r)
    INF = float("inf")
    total = [0] * M
    for t in members:
        dist = [INF] * M
        dq = deque()
        for r in town_regions.get(t, []):
            if dist[r] != 0:
                dist[r] = 0
                dq.append(r)
        while dq:
            u = dq.popleft()
            for v in dual[u]:
                if dist[v] == INF:
                    dist[v] = dist[u] + 1
                    dq.append(v)
        for r in range(M):
            total[r] += dist[r]
    print(min(total))

solve()
