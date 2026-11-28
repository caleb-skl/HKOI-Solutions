# IOI 2005 "Domino" (output-only task).
# The 20 judge inputs are external files (dom1.in .. dom20.in)
# that are not part of this archive; this program is the
# solver: it reads one instance from standard input and
# prints a perfect domino tiling of the board that avoids
# the given separating lines, as (n*m)/2 lines of field
# number pairs. Field numbering: the i-th field (from the
# left) in the j-th row (from the top) is (j-1)*m + i.
# Method: maximum bipartite matching (Hopcroft-Karp) on the
# grid graph with the separated adjacencies removed; the
# task guarantees a tiling exists.

import sys
from collections import deque

sys.setrecursionlimit(1000000)
INF = float("inf")

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    l = data[2]
    blocked = set()
    vals = data[3:]
    for i in range(l):
        p, q = vals[2 * i], vals[2 * i + 1]
        blocked.add((min(p, q), max(p, q)))
    def num(r, c):
        return r * m + c + 1
    adj = {}
    for r in range(n):
        for c in range(m):
            if (r + c) % 2 == 0:
                u = num(r, c)
                lst = []
                for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                    nr, nc = r + dr, c + dc
                    if 0 <= nr < n and 0 <= nc < m:
                        v = num(nr, nc)
                        if (min(u, v), max(u, v)) not in blocked:
                            lst.append(v)
                adj[u] = lst
    pair_u = {u: 0 for u in adj}
    pair_v = {}
    dist = {}
    def bfs():
        dq = deque()
        for u in adj:
            if pair_u[u] == 0:
                dist[u] = 0
                dq.append(u)
            else:
                dist[u] = INF
        dist[0] = INF
        while dq:
            u = dq.popleft()
            if dist[u] < dist[0]:
                for v in adj[u]:
                    w = pair_v.get(v, 0)
                    if dist.get(w, INF) == INF:
                        dist[w] = dist[u] + 1
                        dq.append(w)
        return dist[0] != INF
    def dfs(u):
        for v in adj[u]:
            w = pair_v.get(v, 0)
            if w == 0 or (dist.get(w, INF) == dist[u] + 1 and dfs(w)):
                pair_u[u] = v
                pair_v[v] = u
                return True
        dist[u] = INF
        return False
    while bfs():
        for u in adj:
            if pair_u[u] == 0:
                dfs(u)
    pairs = sorted((u, v) for u, v in pair_u.items() if v != 0)
    sys.stdout.write("\n".join(f"{u} {v}" for u, v in pairs) + "\n")

solve()
