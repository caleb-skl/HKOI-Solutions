# NOI 2006 "Maximum Profit": maximum weight closure
# of a directed graph, via one min cut. Each user
# group is a node of weight +C with edges to its two
# stations; each station is a node of weight -P.
# Closure weight = total positive weights - min cut.

from collections import deque

class Dinic:
    def __init__(self, n):
        self.n = n
        self.adj = [[] for _ in range(n)]
    def add_edge(self, u, v, c):
        self.adj[u].append([v, c, len(self.adj[v])])
        self.adj[v].append([u, 0, len(self.adj[u]) - 1])
    def maxflow(self, s, t):
        flow = 0
        INF = float("inf")
        while True:
            level = [-1] * self.n
            level[s] = 0
            dq = deque([s])
            while dq:
                u = dq.popleft()
                for e in self.adj[u]:
                    if e[1] > 0 and level[e[0]] < 0:
                        level[e[0]] = level[u] + 1
                        dq.append(e[0])
            if level[t] < 0:
                return flow
            it = [0] * self.n
            def dfs(u, f):
                if u == t:
                    return f
                for i in range(it[u], len(self.adj[u])):
                    it[u] = i
                    e = self.adj[u][i]
                    if e[1] > 0 and level[e[0]] == level[u] + 1:
                        r = dfs(e[0], min(f, e[1]))
                        if r:
                            e[1] -= r
                            self.adj[e[0]][e[2]][1] += r
                            return r
                return 0
            while True:
                f = dfs(s, INF)
                if not f:
                    break
                flow += f

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it)
    M = next(it)
    P = [next(it) for _ in range(N)]
    groups = [(next(it) - 1, next(it) - 1, next(it)) for _ in range(M)]
    # nodes: 0..N-1 stations, N..N+M-1 groups, then source, sink
    SRC, SNK = N + M, N + M + 1
    dinic = Dinic(N + M + 2)
    total_pos = 0
    for i, p in enumerate(P):
        if p > 0:
            dinic.add_edge(i, SNK, p)
    for j, (a, b, c) in enumerate(groups):
        node = N + j
        total_pos += c
        dinic.add_edge(SRC, node, c)
        dinic.add_edge(node, a, float("inf"))
        dinic.add_edge(node, b, float("inf"))
    ans = total_pos - dinic.maxflow(SRC, SNK)
    print(max(0, ans))

solve()
