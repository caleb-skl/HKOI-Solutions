import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    adj = [[] for _ in range(n + 1)]
    idx = 1
    for _ in range(n - 1):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)

    def farthest(src):
        dist = [-1] * (n + 1)
        dist[src] = 0
        dq = deque([src])
        far = src
        while dq:
            v = dq.popleft()
            far = v
            for w in adj[v]:
                if dist[w] == -1:
                    dist[w] = dist[v] + 1
                    dq.append(w)
        return far, dist[far]

    a, _ = farthest(1)
    _, edges = farthest(a)
    print(edges + 1)  # nodes = edges + 1

main()
