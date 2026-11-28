import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    indeg = [0] * (n + 1)
    idx = 2
    for _ in range(m):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        indeg[v] += 1
    # Topological order (Kahn's algorithm).
    dq = deque([v for v in range(1, n + 1) if indeg[v] == 0])
    topo = []
    while dq:
        v = dq.popleft()
        topo.append(v)
        for w in adj[v]:
            indeg[w] -= 1
            if indeg[w] == 0:
                dq.append(w)
    ways = [0] * (n + 1)
    ways[1] = 1
    for v in topo:
        if ways[v]:
            for w in adj[v]:
                ways[w] += ways[v]
    print(ways[n])

main()
