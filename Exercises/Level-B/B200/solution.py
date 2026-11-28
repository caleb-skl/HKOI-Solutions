import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(m):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)
    for v in range(1, n + 1):
        adj[v].sort()
    visited = [False] * (n + 1)
    visited[1] = True
    order = []
    dq = deque([1])
    while dq:
        v = dq.popleft()
        order.append(v)
        for w in adj[v]:
            if not visited[w]:
                visited[w] = True
                dq.append(w)
    sys.stdout.write("\n".join(map(str, order)))

main()
