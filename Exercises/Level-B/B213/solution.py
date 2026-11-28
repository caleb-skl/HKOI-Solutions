import sys
import heapq

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, k, t = data[0], data[1], data[2], data[3]
    adj = [[] for _ in range(n + 1)]
    idx = 4
    for _ in range(m):
        u, v, w = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        adj[u].append((v, w))
        adj[v].append((u, w))
    # Layered graph: state (node, used) = at node having zeroed `used` edges.
    INF = 10 ** 18
    dist = [[INF] * (k + 1) for _ in range(n + 1)]
    dist[1][0] = 0
    pq = [(0, 1, 0)]
    while pq:
        d, u, used = heapq.heappop(pq)
        if d != dist[u][used]:
            continue
        for v, w in adj[u]:
            nd = d + w
            if nd < dist[v][used]:
                dist[v][used] = nd
                heapq.heappush(pq, (nd, v, used))
            if used < k and d < dist[v][used + 1]:
                dist[v][used + 1] = d
                heapq.heappush(pq, (d, v, used + 1))
    ans = min(dist[t])
    print(ans if ans != INF else -1)

main()
