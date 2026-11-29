import sys
import heapq

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    pos = 0
    n = data[pos]; h_cnt = data[pos + 1]; f_cnt = data[pos + 2]; K = data[pos + 3]; pos += 4
    adj = [[] for _ in range(n)]
    for _ in range(h_cnt):
        u = data[pos] - 1; v = data[pos + 1] - 1; w = data[pos + 2]; pos += 3
        adj[u].append((v, w, 1))  # highway: fatigue +w
        adj[v].append((u, w, 1))
    for _ in range(f_cnt):
        u = data[pos] - 1; v = data[pos + 1] - 1; w = data[pos + 2]; pos += 3
        adj[u].append((v, w, -1))  # ferry: fatigue -w (floor 0)
        adj[v].append((u, w, -1))
    INF = float("inf")
    # state: (city, fatigue 0..K); resting at a city costs K and resets
    # fatigue to 0, modelled as an edge (u, f) -> (u, 0) with cost K.
    dist = [[INF] * (K + 1) for _ in range(n)]
    dist[0][0] = 0
    pq = [(0, 0, 0)]
    while pq:
        d, u, f = heapq.heappop(pq)
        if d != dist[u][f]:
            continue
        if f > 0 and d + K < dist[u][0]:
            dist[u][0] = d + K
            heapq.heappush(pq, (d + K, u, 0))
        for (v, w, kind) in adj[u]:
            if kind == 1:
                nf = f + w
                if nf > K:
                    continue
            else:
                nf = f - w
                if nf < 0:
                    nf = 0
            nd = d + w
            if nd < dist[v][nf]:
                dist[v][nf] = nd
                heapq.heappush(pq, (nd, v, nf))
    print(min(dist[n - 1]))

if __name__ == "__main__":
    solve()
