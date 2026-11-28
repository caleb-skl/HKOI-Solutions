import sys
sys.setrecursionlimit(1 << 25)

# IOI 2010 "Traffic Congestion" (HKOI version). Cities form a
# tree; if the arena is built in city a, every other city's
# people travel to a, and the congestion is the maximum, over
# all roads, of the number of people travelling along that road.
# Minimise the congestion over the choice of a.
#
# Input format (see the README for the full evidence): N, then
# N-1 lines S_i D_i P_i describing the roads. The page's prose
# says P_i is the population of S_i, but its own worked example
# refutes that (city 2 must have 10 people, while its S_i line
# says 20). The reading that fits the worked example and
# samples 1, 2 and 4 is: each city takes the P_i of the FIRST
# line in which it appears, as either endpoint. (Sample 3 as
# printed is irreconcilable under every reading -- see the
# README.) With populations known, rooting the tree anywhere
# gives every directed side sum by rerooting: for city a the
# congestion is the maximum side sum over its incident roads,
# and the answer is the minimum over a.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:]
    pop = [None] * n
    adj = [[] for _ in range(n)]
    idx = 0
    for _ in range(n - 1):
        s, d, p = vals[idx], vals[idx + 1], vals[idx + 2]
        idx += 3
        adj[s].append(d)
        adj[d].append(s)
        if pop[s] is None:
            pop[s] = p
        if pop[d] is None:
            pop[d] = p
    pop = [p if p is not None else 0 for p in pop]
    total = sum(pop)
    parent = [-1] * n
    order = [0]
    parent[0] = -2
    for u in order:
        for v in adj[u]:
            if parent[v] == -1:
                parent[v] = u
                order.append(v)
    sub = pop[:]
    for u in reversed(order):
        if parent[u] >= 0:
            sub[parent[u]] += sub[u]
    ans = None
    for a in range(n):
        worst = 0
        for b in adj[a]:
            side = sub[b] if parent[b] == a else total - sub[a]
            if side > worst:
                worst = side
        ans = worst if ans is None else min(ans, worst)
    print(ans)

solve()
