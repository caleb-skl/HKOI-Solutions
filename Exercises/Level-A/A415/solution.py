import sys
from collections import deque
sys.setrecursionlimit(1 << 25)

class Dinic:
    """Dinic's algorithm on a graph with nodes 0..n-1.
    Edges are stored as [to, capacity, reverse_index] in adjacency lists."""

    def __init__(self, n):
        self.n = n
        self.adj = [[] for _ in range(n)]

    def add_edge(self, u, v, c):
        self.adj[u].append([v, c, len(self.adj[v])])
        self.adj[v].append([u, 0, len(self.adj[u]) - 1])

    def max_flow(self, s, t):
        flow = 0
        INF = 10 ** 18
        adj = self.adj
        while True:
            level = [-1] * self.n
            level[s] = 0
            dq = deque([s])
            while dq:
                v = dq.popleft()
                for to, cap, rev in adj[v]:
                    if cap > 0 and level[to] == -1:
                        level[to] = level[v] + 1
                        dq.append(to)
            if level[t] == -1:
                return flow
            it = [0] * self.n

            def dfs(v, f):
                if v == t:
                    return f
                for i in range(it[v], len(adj[v])):
                    it[v] = i
                    to, cap, rev = adj[v][i]
                    if cap > 0 and level[to] == level[v] + 1:
                        pushed = dfs(to, f if f < cap else cap)
                        if pushed:
                            adj[v][i][1] -= pushed
                            adj[to][rev][1] += pushed
                            return pushed
                return 0

            while True:
                pushed = dfs(s, INF)
                if not pushed:
                    break
                flow += pushed

    def reachable_from(self, s):
        seen = [False] * self.n
        seen[s] = True
        stack = [s]
        while stack:
            v = stack.pop()
            for to, cap, rev in self.adj[v]:
                if cap > 0 and not seen[to]:
                    seen[to] = True
                    stack.append(to)
        return seen

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    idx = 2
    revenues = []
    deps = []
    for _ in range(n):
        r, k = data[idx], data[idx + 1]
        idx += 2
        revenues.append(r)
        deps.append([x - 1 for x in data[idx:idx + k]])
        idx += k
    costs = data[idx:idx + m]
    # Maximum weight closure: project nodes have weight +R_i, machine nodes
    # weight -C_j, with an infinite arc from each project to each machine it
    # depends on (doing the project forces buying the machine).
    SRC, SNK = n + m, n + m + 1
    dinic = Dinic(n + m + 2)
    total_pos = 0
    for i in range(n):
        dinic.add_edge(SRC, i, revenues[i])
        total_pos += revenues[i]
    for j in range(m):
        dinic.add_edge(n + j, SNK, costs[j])
    INF = total_pos + 1
    for i in range(n):
        for j in deps[i]:
            dinic.add_edge(i, n + j, INF)
    dinic.max_flow(SRC, SNK)
    reach = dinic.reachable_from(SRC)
    projects = [i + 1 for i in range(n) if reach[i]]
    machines = [j + 1 for j in range(m) if reach[n + j]]
    profit = sum(revenues[i - 1] for i in projects) - sum(costs[j - 1] for j in machines)
    out = [str(profit), f"{len(projects)} {len(machines)}",
           " ".join(map(str, projects)), " ".join(map(str, machines))]
    sys.stdout.write("\n".join(out))

main()
