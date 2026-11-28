import sys
import heapq

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 3:
        return
    n = data[0]
    start, dest = data[1], data[2]
    adj = [[] for _ in range(n + 1)]
    vals = data[3:]
    for i in range(0, len(vals) - 2, 3):
        u, v, w = vals[i], vals[i + 1], vals[i + 2]
        if u == 0 and v == 0 and w == 0:
            break
        adj[u].append((v, w))
        adj[v].append((u, w))
    INF = float("inf")
    dist = [INF] * (n + 1)
    prev = [0] * (n + 1)
    dist[start] = 0
    pq = [(0, start)]
    while pq:
        d, u = heapq.heappop(pq)
        if d > dist[u]:
            continue
        if u == dest:
            break
        for v, w in adj[u]:
            nd = d + w
            if nd < dist[v]:
                dist[v] = nd
                prev[v] = u
                heapq.heappush(pq, (nd, v))
    path = []
    cur = dest
    while cur != 0:
        path.append(cur)
        if cur == start:
            break
        cur = prev[cur]
    path.reverse()
    print(dist[dest])
    print(" ".join(map(str, path)))

main()
