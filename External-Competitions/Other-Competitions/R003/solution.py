# Road Construction: minimum edges to add so the
# connected graph has no bridges. Contract each
# 2-edge-connected component; the bridges form a
# tree; pairing up its leaves shows ceil(leaves/2)
# edges are necessary and sufficient (0 if the
# graph is already bridgeless).

import sys
sys.setrecursionlimit(100000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n, r = next(it), next(it)
    adj = [[] for _ in range(n)]
    edges = []
    for eid in range(r):
        v, w = next(it) - 1, next(it) - 1
        edges.append((v, w))
        adj[v].append((w, eid))
        adj[w].append((v, eid))
    disc = [-1] * n
    low = [0] * n
    is_bridge = [False] * r
    timer = [0]
    def dfs(u, parent_eid):
        disc[u] = low[u] = timer[0]
        timer[0] += 1
        for (v, eid) in adj[u]:
            if eid == parent_eid:
                continue
            if disc[v] == -1:
                dfs(v, eid)
                low[u] = min(low[u], low[v])
                if low[v] > disc[u]:
                    is_bridge[eid] = True
            else:
                low[u] = min(low[u], disc[v])
    dfs(0, -1)
    comp = [-1] * n
    nc = 0
    for s in range(n):
        if comp[s] != -1:
            continue
        stack = [s]
        comp[s] = nc
        while stack:
            u = stack.pop()
            for (v, eid) in adj[u]:
                if not is_bridge[eid] and comp[v] == -1:
                    comp[v] = nc
                    stack.append(v)
        nc += 1
    if nc == 1:
        print(0)
        return
    deg = [0] * nc
    for eid, (v, w) in enumerate(edges):
        if is_bridge[eid]:
            deg[comp[v]] += 1
            deg[comp[w]] += 1
    leaves = sum(1 for d in deg if d == 1)
    print((leaves + 1) // 2)

solve()
