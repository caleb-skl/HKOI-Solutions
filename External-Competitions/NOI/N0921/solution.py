# NOI 2009 "Plants vs. Zombies".
# Plant u can be attacked only after (a) the plant
# on its right in its row and (b) every plant whose
# attack set contains u's cell. These prerequisites
# form a directed graph; a set of defeated plants is
# feasible iff it is closed under prerequisites and
# contains no directed cycle of prerequisites (a
# cycle can never be started). Strongly connected
# components of size > 1 are therefore impossible,
# and so is everything that (transitively) requires
# them. Removing those leaves a DAG, on which the
# best feasible set is a maximum weight closure,
# computed by one min cut.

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
sys.setrecursionlimit(1000000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it)
    M = next(it)
    V = N * M
    score = [0] * V
    pre = [[] for _ in range(V)]  # pre[u] = prerequisites of u
    def idx(r, c):
        return r * M + c
    for r in range(N):
        for c in range(M):
            u = idx(r, c)
            score[u] = next(it)
            w = next(it)
            for _ in range(w):
                r1, c1 = next(it), next(it)
                pre[idx(r1, c1)].append(u)  # u attacks (r1,c1): u is a prerequisite of it
            if c + 1 < M:
                pre[u].append(idx(r, c + 1))
    # Kosaraju
    adj = pre
    radj = [[] for _ in range(V)]
    for u in range(V):
        for v in adj[u]:
            radj[v].append(u)
    seen = [False] * V
    order = []
    def dfs1(u):
        seen[u] = True
        for v in adj[u]:
            if not seen[v]:
                dfs1(v)
        order.append(u)
    for u in range(V):
        if not seen[u]:
            dfs1(u)
    comp = [-1] * V
    def dfs2(u, c):
        comp[u] = c
        for v in radj[u]:
            if comp[v] < 0:
                dfs2(v, c)
    nc = 0
    for u in reversed(order):
        if comp[u] < 0:
            dfs2(u, nc)
            nc += 1
    size = [0] * nc
    for c in comp:
        size[c] += 1
    poisoned = [size[c] > 1 for c in range(nc)]
    # propagate: a node is impossible if any prerequisite is impossible
    # prerequisites of u are adj[u]; u impossible if exists v in adj[u] impossible
    # iterate in reverse topological order of the SCC DAG: process components
    # in reverse order of dfs finish (order list is postorder of adj)
    impossible = [poisoned[comp[u]] for u in range(V)]
    for u in order:  # postorder: prerequisites (adj) appear before u? adj edges u->pre:
        # pre nodes come AFTER u in postorder for edge u->pre? In dfs1, pre is
        # visited from u, so pre finishes earlier -> appears earlier in order.
        # We need pre's impossibility known before u: order is finish order,
        # so iterate in the order given (pre finished first).
        if not impossible[u]:
            for v in adj[u]:
                if impossible[v]:
                    impossible[u] = True
                    break
    alive = [not impossible[u] for u in range(V)]
    SRC, SNK = V, V + 1
    dinic = Dinic(V + 2)
    total_pos = 0
    INF = float("inf")
    for u in range(V):
        if not alive[u]:
            continue
        if score[u] > 0:
            dinic.add_edge(SRC, u, score[u])
            total_pos += score[u]
        elif score[u] < 0:
            dinic.add_edge(u, SNK, -score[u])
        for v in adj[u]:
            if alive[v]:
                dinic.add_edge(u, v, INF)
    ans = total_pos - dinic.maxflow(SRC, SNK)
    print(max(0, ans))

solve()
