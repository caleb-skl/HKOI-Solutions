import sys
from collections import deque
sys.setrecursionlimit(10000)

class Dinic:
    def __init__(self, n):
        self.n = n
        self.adj = [[] for _ in range(n)]

    def add_edge(self, u, v, c):
        fwd = [v, c, None]  # to, capacity, reverse edge placeholder
        rev = [u, 0, fwd]
        fwd[2] = rev
        self.adj[u].append(fwd)
        self.adj[v].append(rev)

    def max_flow(self, s, t):
        flow = 0
        INF = 10 ** 18
        while True:
            level = [-1] * self.n
            level[s] = 0
            dq = deque([s])
            while dq:
                v = dq.popleft()
                for to, cap, rev in self.adj[v]:
                    if cap > 0 and level[to] == -1:
                        level[to] = level[v] + 1
                        dq.append(to)
            if level[t] == -1:
                return flow
            it = [0] * self.n

            def dfs(v, f):
                if v == t:
                    return f
                for i in range(it[v], len(self.adj[v])):
                    it[v] = i
                    to, cap, rev = self.adj[v][i]
                    if cap > 0 and level[to] == level[v] + 1:
                        pushed = dfs(to, min(f, cap))
                        if pushed:
                            # mutate capacities in place
                            self.adj[v][i][1] -= pushed
                            rev[1] += pushed
                            return pushed
                return 0

            while True:
                pushed = dfs(s, INF)
                if not pushed:
                    break
                flow += pushed

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, s, t = data[0], data[1], data[2] - 1, data[3] - 1
    dinic = Dinic(n)
    idx = 4
    for _ in range(m):
        u, v, c = data[idx] - 1, data[idx + 1] - 1, data[idx + 2]
        idx += 3
        if c:
            dinic.add_edge(u, v, c)
    print(dinic.max_flow(s, t))

main()
