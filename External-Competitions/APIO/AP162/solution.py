# APIO 2016 "Fireworks".
# Adjust fuse lengths (new lengths >= 0, cost =
# sum of absolute changes) so every explosive is
# at the same distance from the switch (junction
# 1). Exact DP: for each node u, g_u[s] = minimum
# cost inside u's subtree making every explosive
# below u exactly s away from u. An explosive has
# g[0] = 0, g[s > 0] = infinity; a junction starts
# at 0 and folds in each child v (edge length c)
# by the convolution min over new lengths c' of
# |c' - c| + g_v[s - c']. The answer is min_s
# g_1[s]. The table runs over s up to the total
# fuse length, so this is an exact reference
# implementation suited to moderate totals; the
# intended full-scale method is the slope trick
# on the same convex functions g_u.

import sys
sys.setrecursionlimit(1000000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N, M = next(it), next(it)
    total = N + M
    children = [[] for _ in range(total + 1)]
    ecost = [0] * (total + 1)
    CAP = 0
    for i in range(2, total + 1):
        p, c = next(it), next(it)
        children[p].append(i)
        ecost[i] = c
        CAP += c
    INF = float("inf")
    # iterative postorder
    order = []
    stack = [1]
    while stack:
        u = stack.pop()
        order.append(u)
        for v in children[u]:
            stack.append(v)
    G = [None] * (total + 1)
    for u in reversed(order):
        if u > N:
            g = [INF] * (CAP + 1)
            g[0] = 0
        else:
            g = [0] * (CAP + 1)
        for v in children[u]:
            gv = G[v]
            G[v] = None
            c = ecost[v]
            conv = [INF] * (CAP + 1)
            for s in range(CAP + 1):
                best = INF
                # c' from 0..s; gv index s - c'
                for cp in range(s + 1):
                    gvval = gv[s - cp]
                    if gvval != INF:
                        val = (cp - c if cp >= c else c - cp) + gvval
                        if val < best:
                            best = val
                conv[s] = best
            g = [a + b if a != INF and b != INF else INF for a, b in zip(g, conv)]
        G[u] = g
    print(min(G[1]))

solve()
