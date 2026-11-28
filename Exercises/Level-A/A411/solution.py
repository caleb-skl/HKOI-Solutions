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
    n, m = data[0], data[1]
    edges = []
    idx = 2
    for _ in range(m):
        edges.append((data[idx] - 1, data[idx + 1] - 1))
        idx += 2
    # (1) Edge-disjoint: unit capacity on every road.
    d1 = Dinic(n)
    for u, v in edges:
        d1.add_edge(u, v, 1)
    edge_disjoint = d1.max_flow(0, n - 1)
    # (2) Vertex-disjoint: split each junction v (except 1 and N) into
    # v_in -> v_out with capacity 1; roads go from u_out to v_in.
    def vin(v):
        return 2 * v

    def vout(v):
        return 2 * v + 1

    d2 = Dinic(2 * n)
    INF = 10 ** 9
    for v in range(n):
        cap = INF if v in (0, n - 1) else 1
        d2.add_edge(vin(v), vout(v), cap)
    for u, v in edges:
        d2.add_edge(vout(u), vin(v), 1)
    vertex_disjoint = d2.max_flow(vout(0), vin(n - 1))
    print(edge_disjoint, vertex_disjoint)

main()
