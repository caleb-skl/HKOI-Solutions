import sys
sys.setrecursionlimit(1 << 25)

# IOI 2011 "Race" (HKOI version). Find a path in the tree whose
# total length is exactly K, minimising the number of edges;
# output -1 if there is none. Centroid decomposition: for each
# centroid, best[d] holds the minimum number of edges of a path
# from the centroid with total length d (d <= K) seen in the
# subtrees processed so far; paths through the centroid combine
# two such halves (or the centroid alone).

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); K = next(it)
    adj = [[] for _ in range(n)]
    for _ in range(n - 1):
        a = next(it); b = next(it); c = next(it)
        adj[a].append((b, c))
        adj[b].append((a, c))
    if K == 0:
        print(-1)
        return
    INF = 10 ** 9
    best = [INF] * (K + 1)
    ans = [INF]
    removed = [False] * n
    size = [0] * n
    dead = [False] * n

    def collect(entry):
        # nodes of the component containing entry
        nodes = []
        stack = [entry]
        dead[entry] = True
        while stack:
            u = stack.pop()
            nodes.append(u)
            for v, _ in adj[u]:
                if not removed[v] and not dead[v]:
                    dead[v] = True
                    stack.append(v)
        for u in nodes:
            dead[u] = False
        return nodes

    def process(cent):
        used = [0]
        best[0] = 0
        for nb, w in adj[cent]:
            if removed[nb]:
                continue
            paths = []
            stack = [(nb, cent, w, 1)]
            while stack:
                u, p, dist, edges = stack.pop()
                if dist > K:
                    continue
                paths.append((dist, edges))
                for v, w2 in adj[u]:
                    if v != p and not removed[v]:
                        stack.append((v, u, dist + w2, edges + 1))
            for dist, edges in paths:
                other = best[K - dist]
                if other + edges < ans[0]:
                    ans[0] = other + edges
            for dist, edges in paths:
                if edges < best[dist]:
                    if best[dist] == INF:
                        used.append(dist)
                    best[dist] = edges
        for d in used:
            best[d] = INF

    stack = [0]
    while stack:
        entry = stack.pop()
        nodes = collect(entry)
        for u in nodes:
            size[u] = 1
        for u in reversed(nodes):
            for v, _ in adj[u]:
                if not removed[v] and u != v:
                    pass
        # compute sizes bottom-up: nodes are in BFS/DFS order from
        # entry, so process in reverse with parent tracking
        parent = {entry: -1}
        order = [entry]
        for u in order:
            for v, _ in adj[u]:
                if not removed[v] and v not in parent:
                    parent[v] = u
                    order.append(v)
        for u in reversed(order):
            for v, _ in adj[u]:
                if not removed[v] and parent.get(v, -2) == u:
                    size[u] += size[v]
        total = len(order)
        cent = entry
        for u in order:
            mx = total - size[u]
            for v, _ in adj[u]:
                if not removed[v] and parent.get(v, -2) == u:
                    mx = max(mx, size[v])
            if mx <= total // 2:
                cent = u
                break
        process(cent)
        removed[cent] = True
        for v, _ in adj[cent]:
            if not removed[v]:
                stack.append(v)
    print(ans[0] if ans[0] != INF else -1)

solve()
