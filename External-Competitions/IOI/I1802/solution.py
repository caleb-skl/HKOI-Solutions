import sys
import heapq

# Output-only task (statement on M1861): read the existing network and
# the queries, and output a set of new roads, each of length Lmin (the
# minimum length of an existing road), that reduces the total query
# distance W. Greedy heuristic: repeatedly add the single road with the
# largest exact reduction in W (recomputed with Dijkstra from every
# distinct query source), stopping when no road improves W.

def dijkstra(n, adj, src):
    dist = [None] * n
    dist[src] = 0
    pq = [(0, src)]
    while pq:
        d, u = heapq.heappop(pq)
        if dist[u] != d:
            continue
        for v, w in adj[u]:
            nd = d + w
            if dist[v] is None or nd < dist[v]:
                dist[v] = nd
                heapq.heappush(pq, (nd, v))
    return dist

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, k = data[0], data[1], data[2]
    idx = 3
    adj = [[] for _ in range(n)]
    Lmin = None
    edges = set()
    for _ in range(m):
        a, b, l = data[idx] - 1, data[idx + 1] - 1, data[idx + 2]
        idx += 3
        adj[a].append((b, l))
        adj[b].append((a, l))
        edges.add((min(a, b), max(a, b)))
        Lmin = l if Lmin is None else min(Lmin, l)
    queries = []
    for _ in range(k):
        s, t = data[idx] - 1, data[idx + 1] - 1
        idx += 2
        queries.append((s, t))
    if Lmin is None:
        print(0)
        return
    sources = sorted({s for s, _ in queries} | {t for _, t in queries})
    def total_W2():
        tot = 0
        dists = {s: dijkstra(n, adj, s) for s in sources}
        for a, b in queries:
            tot += dists[a][b]
        return tot
    W = total_W2()
    added = []
    added_set = set()
    while True:
        best_gain = 0
        best_edge = None
        # candidate endpoints: cities appearing in queries first (they
        # are the only ones that can reduce W), then all pairs among them
        cand = sources
        dists = {s: dijkstra(n, adj, s) for s in cand}
        for ii in range(len(cand)):
            for jj in range(ii + 1, len(cand)):
                a, b = cand[ii], cand[jj]
                key = (min(a, b), max(a, b))
                if key in added_set:
                    continue
                if dists[a][b] is not None and dists[a][b] <= Lmin:
                    continue
                gain = 0
                for s, t in queries:
                    cur = dists[s][t]
                    via = min(dists[s][a] + Lmin + dists[b][t],
                              dists[s][b] + Lmin + dists[a][t])
                    if via < cur:
                        gain += cur - via
                if gain > best_gain:
                    best_gain = gain
                    best_edge = (a, b)
        if best_edge is None:
            break
        a, b = best_edge
        adj[a].append((b, Lmin))
        adj[b].append((a, Lmin))
        added.append((a + 1, b + 1))
        added_set.add((min(a, b), max(a, b)))
        W -= best_gain
    out = [str(len(added))]
    for a, b in added:
        out.append(f"{a} {b}")
    sys.stdout.write("\n".join(out))

main()
