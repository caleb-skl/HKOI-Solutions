# NOI 2008 "Volunteer Recruitment": minimum-cost
# flow on the day-boundary chain. Boundary i (0..N)
# has supply b_i = A_{i+1} - A_i (with A_0 = A_{N+1}
# = 0): a backward chain edge i+1 -> i of infinite
# capacity and cost 0 carries the excess coverage of
# day i+1 over its demand, and an edge S_j - 1 -> T_j
# of infinite capacity and cost C_j carries the
# number of type-j volunteers hired. For any
# supply-satisfying flow, day i's coverage equals
# A_i + (flow on the backward edge into day i), so
# demands are met exactly when the flow satisfies
# the supplies, and the flow cost is the hiring
# cost. Solved with successive shortest paths.

import sys
from heapq import heappush, heappop

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it)
    M = next(it)
    A = [0] + [next(it) for _ in range(N)] + [0]
    types = [(next(it), next(it), next(it)) for _ in range(M)]
    # nodes: 0..N boundaries, SRC = N+1, SNK = N+2
    SRC, SNK = N + 1, N + 2
    NN = N + 3
    adj = [[] for _ in range(NN)]
    def add_edge(u, v, cap, cost):
        adj[u].append([v, cap, cost, len(adj[v])])
        adj[v].append([u, 0, -cost, len(adj[u]) - 1])
    INF = float("inf")
    for i in range(N):
        add_edge(i + 1, i, INF, 0)  # backward chain edge
    for (S, T, C) in types:
        add_edge(S - 1, T, INF, C)
    need = 0
    for i in range(N + 1):
        b = A[i + 1] - A[i]
        if b > 0:
            add_edge(SRC, i, b, 0)
            need += b
        elif b < 0:
            add_edge(i, SNK, -b, 0)
    add_edge(N, 0, 0, 0)  # placeholder (unused)
    # successive shortest paths (potentials; costs may be negative on
    # residual edges, initial potentials from Bellman-Ford once)
    pot = [0] * NN
    # Bellman-Ford init
    for _ in range(NN):
        upd = False
        for u in range(NN):
            for e in adj[u]:
                if e[1] > 0 and pot[e[0]] > pot[u] + e[2]:
                    pot[e[0]] = pot[u] + e[2]
                    upd = True
        if not upd:
            break
    flow = 0
    cost = 0
    while flow < need:
        dist = [INF] * NN
        dist[SRC] = 0
        prev = [None] * NN
        pq = [(0, SRC)]
        while pq:
            d, u = heappop(pq)
            if d > dist[u]:
                continue
            for ei, e in enumerate(adj[u]):
                if e[1] > 0:
                    nd = d + e[2] + pot[u] - pot[e[0]]
                    if nd < dist[e[0]]:
                        dist[e[0]] = nd
                        prev[e[0]] = (u, ei)
                        heappush(pq, (nd, e[0]))
        if dist[SNK] == INF:
            break
        for i in range(NN):
            if dist[i] < INF:
                pot[i] += dist[i]
        aug = need - flow
        v = SNK
        while v != SRC:
            u, ei = prev[v]
            aug = min(aug, adj[u][ei][1])
            v = u
        v = SNK
        while v != SRC:
            u, ei = prev[v]
            e = adj[u][ei]
            e[1] -= aug
            adj[v][e[3]][1] += aug
            cost += aug * e[2]
            v = u
        flow += aug
    print(cost)

solve()
