# NOI 2018 "歸程" (The Journey Home).
# Walking distances: one Dijkstra from node 1 over the
# lengths l gives d[x] = cheapest all-walking route.
# Driving from v at water level p reaches exactly v's
# component in the graph of edges with a > p, so the
# answer is the minimum d over that component. By the
# maximin property the components are the same in a
# maximum spanning tree; processing its edges in
# decreasing a with a DSU builds a Kruskal
# reconstruction tree whose every node stores the
# minimum d of its leaves and the altitude of the
# merge that created it. A query lifts v to the
# highest ancestor whose merge altitude is still
# > p (binary lifting) and reads off the stored
# minimum. Queries are decoded online with lastans.

import sys
from heapq import heappush, heappop

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    T = next(it)
    out = []
    LOG = 20
    for _ in range(T):
        n = next(it)
        m = next(it)
        edges = []
        adj = [[] for _ in range(n + 1)]
        for _ in range(m):
            u, v, l, a = next(it), next(it), next(it), next(it)
            edges.append((a, u, v))
            adj[u].append((v, l))
            adj[v].append((u, l))
        INF = float("inf")
        d = [INF] * (n + 1)
        d[1] = 0
        pq = [(0, 1)]
        while pq:
            du, u = heappop(pq)
            if du > d[u]:
                continue
            for v, l in adj[u]:
                nd = du + l
                if nd < d[v]:
                    d[v] = nd
                    heappush(pq, (nd, v))
        # Kruskal reconstruction tree
        size = 2 * n + 5
        val = [-1] * size      # merge altitude of an internal node
        mn = [0] * size        # minimum d among its leaves
        up = [[0] * LOG for _ in range(size)]
        for i in range(1, n + 1):
            mn[i] = d[i]
        dsu = list(range(size))
        rep = list(range(size))  # DSU root -> reconstruction node
        def find(x):
            while dsu[x] != x:
                dsu[x] = dsu[dsu[x]]
                x = dsu[x]
            return x
        node_cnt = n
        edges.sort(reverse=True)
        for a, u, v in edges:
            ru, rv = find(u), find(v)
            if ru == rv:
                continue
            node_cnt += 1
            w = node_cnt
            val[w] = a
            mn[w] = mn[rep[ru]] if mn[rep[ru]] < mn[rep[rv]] else mn[rep[rv]]
            up[rep[ru]][0] = w
            up[rep[rv]][0] = w
            dsu[ru] = w
            dsu[rv] = w
            dsu[w] = w
            rep[w] = w
            if node_cnt >= 2 * n - 1:
                break
        root = rep[find(1)]
        for k in range(1, LOG):
            for i in range(1, node_cnt + 1):
                anc = up[i][k - 1]
                up[i][k] = up[anc][k - 1] if anc else 0
        Q = next(it)
        K = next(it)
        S = next(it)
        lastans = 0
        for _ in range(Q):
            v0 = next(it)
            p0 = next(it)
            v = (v0 + K * lastans - 1) % n + 1
            p = (p0 + K * lastans) % (S + 1)
            node = v
            for k in range(LOG - 1, -1, -1):
                anc = up[node][k]
                if anc and val[anc] > p:
                    node = anc
            lastans = mn[node]
            out.append(str(lastans))
    sys.stdout.write("\n".join(out) + "\n")

solve()
