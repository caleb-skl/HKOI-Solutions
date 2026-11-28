import sys
from collections import deque

class Dinic:
    def __init__(self, n):
        self.n = n
        self.graph = [[] for _ in range(n)]

    def add_edge(self, u, v, cap):
        self.graph[u].append([v, cap, len(self.graph[v])])
        self.graph[v].append([u, 0, len(self.graph[u]) - 1])

    def bfs(self, s, t, level):
        q = deque([s])
        for i in range(self.n):
            level[i] = -1
        level[s] = 0
        while q:
            u = q.popleft()
            for v, cap, rev in self.graph[u]:
                if cap > 0 and level[v] == -1:
                    level[v] = level[u] + 1
                    q.append(v)
        return level[t] != -1

    def dfs(self, u, t, f, level, it):
        if u == t:
            return f
        for i in range(it[u], len(self.graph[u])):
            it[u] = i
            v, cap, rev = self.graph[u][i]
            if cap > 0 and level[v] == level[u] + 1:
                ret = self.dfs(v, t, min(f, cap), level, it)
                if ret:
                    # update
                    self.graph[u][i][1] -= ret
                    self.graph[v][rev][1] += ret
                    return ret
        return 0

    def max_flow(self, s, t):
        flow = 0
        level = [0] * self.n
        INF = float("inf")
        while self.bfs(s, t, level):
            it = [0] * self.n
            while True:
                f = self.dfs(s, t, INF, level, it)
                if not f:
                    break
                flow += f
        return flow

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 3:
        return
    N, M, cmax = data[0], data[1], data[2]
    idx = 3
    p = [0] * N
    c_in = [0] * N
    for _ in range(N):
        u, s, pp, cc, d = data[idx:idx + 5]
        idx += 5
        p[u] = pp
        c_in[u] = cc
    edges = []
    for _ in range(M):
        u, v, l = data[idx:idx + 3]
        idx += 3
        edges.append((u, v, l))
    SS = N
    TT = N + 1
    dinic = Dinic(N + 2)
    total_supply = 0
    for u in range(N):
        if p[u] > 0:
            dinic.add_edge(SS, u, p[u])
            total_supply += p[u]
        elif c_in[u] > 0:
            dinic.add_edge(u, TT, cmax)
    for u, v, l in edges:
        if l > 0:
            dinic.add_edge(u, v, l)
            dinic.add_edge(v, u, l)
    print(dinic.max_flow(SS, TT))

main()
