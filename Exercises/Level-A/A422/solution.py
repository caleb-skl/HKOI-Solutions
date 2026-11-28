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
    G = data[idx:idx + m]
    idx += m
    listings = []  # (day, ingredient, L, R)
    day_cap = []
    for day in range(n):
        c_i, d_i = data[idx], data[idx + 1]
        idx += 2
        day_cap.append(d_i)
        for _ in range(c_i):
            t, L, R = data[idx], data[idx + 1], data[idx + 2]
            idx += 3
            listings.append((day, t, L, R))
    total_R = sum(R for _, _, _, R in listings)
    # Circulation model with lower bounds.
    # Nodes: 0 = S, 1..n = days, n+1..n+m = ingredients, n+m+1 = T.
    S = 0
    T = n + m + 1
    NN = T + 1
    edges = []  # (u, v, lower, upper)
    for day in range(n):
        edges.append((S, 1 + day, 0, day_cap[day]))
    for day, t, L, R in listings:
        edges.append((1 + day, n + 1 + t, L, R))
    for x in range(m):
        edges.append((n + 1 + x, T, G[x], total_R))
    BACK = len(edges)
    edges.append((T, S, 0, total_R))
    # Lower-bound transformation: capacity u - l, node balances.
    bal = [0] * NN
    dinic = Dinic(NN + 2)
    SS, TT = NN, NN + 1
    edge_refs = []  # (u, adjacency index of forward edge, capacity u - l, lower)
    for u, v, lo, hi in edges:
        cap = hi - lo
        bal[u] -= lo
        bal[v] += lo
        dinic.adj[u].append([v, cap, len(dinic.adj[v])])
        dinic.adj[v].append([u, 0, len(dinic.adj[u]) - 1])
        edge_refs.append((u, len(dinic.adj[u]) - 1, cap, lo))
    # bal[v] = (lower bounds into v) - (lower bounds out of v). Writing
    # f = lower + g on every edge, conservation of f says the transformed
    # flow g must have net inflow -bal[v] at v. In the standard reduction
    # the super source SS feeds the nodes with bal[v] > 0 and the nodes
    # with bal[v] < 0 drain into the super sink TT; a feasible circulation
    # exists iff the SS -> TT max flow saturates every demand edge.
    demand = 0
    for v in range(NN):
        if bal[v] > 0:
            dinic.add_edge(SS, v, bal[v])
            demand += bal[v]
        elif bal[v] < 0:
            dinic.add_edge(v, TT, -bal[v])
    flow = dinic.max_flow(SS, TT)
    if flow < demand:
        print(-1)
        return
    # Recover the feasible flow on the T -> S edge.
    u_ts, pos_ts, cap_ts, lo_ts = edge_refs[BACK]
    f_ts = lo_ts + (cap_ts - dinic.adj[u_ts][pos_ts][1])
    # Maximise: push as much additional flow as possible from S to T through
    # the residual network of the other edges (their flows stay within
    # [lower, upper] via residual capacities u - f and f - l).
    # Build the residual max-flow instance over the original edges except BACK.
    dinic2 = Dinic(NN)
    for ei, (u, v, lo, hi) in enumerate(edges):
        if ei == BACK:
            continue
        uu, posi, capi, loi = edge_refs[ei]
        f = loi + (capi - dinic.adj[uu][posi][1])
        if hi - f > 0:
            dinic2.add_edge(u, v, hi - f)
        if f - lo > 0:
            dinic2.add_edge(v, u, f - lo)
    extra = dinic2.max_flow(S, T)
    print(f_ts + extra)

main()
