import sys
from collections import deque


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    p = 0
    N, K = data[p], data[p + 1]
    p += 2
    p += max(0, N - 1)  # skip C_1..C_{N-1}

    def read_node(p):
        l = data[p]
        p += 1
        node = tuple(data[p:p + l])
        p += l
        return node, p

    nodes = set()
    edges = []
    for _ in range(K):
        u, p = read_node(p)
        v, p = read_node(p)
        edges.append((u, v))
        nodes.add(u)
        nodes.add(v)
    X, p = read_node(p)
    Y, p = read_node(p)
    nodes.add(X)
    nodes.add(Y)

    adj = {}
    allnodes = set()
    for nd in nodes:
        for i in range(1, len(nd) + 1):
            allnodes.add(nd[:i])
    for nd in allnodes:
        adj.setdefault(nd, [])
        if len(nd) > 1:
            par = nd[:-1]
            adj[nd].append(par)
            adj.setdefault(par, []).append(nd)
    for u, v in edges:
        adj[u].append(v)
        adj[v].append(u)

    dist = {X: 0}
    dq = deque([X])
    while dq:
        cur = dq.popleft()
        if cur == Y:
            break
        for nb in adj[cur]:
            if nb not in dist:
                dist[nb] = dist[cur] + 1
                dq.append(nb)
    print(dist[Y])


if __name__ == "__main__":
    solve()
