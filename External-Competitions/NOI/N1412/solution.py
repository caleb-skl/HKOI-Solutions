# NOI 2014 "魔法森林" (Magic Forest).
# A route's cost is (max a on it, max b on it); minimise
# the sum of the two maxima. Exact bicriteria label
# setting: each vertex keeps a Pareto frontier of
# (A, B) labels (A strictly increasing, B strictly
# decreasing along the frontier). Extending a label
# over an edge takes componentwise maxima with the
# edge's (a, b); a label dominated by another label at
# the same vertex can never lead to a better route and
# is discarded. A priority queue ordered by A + B
# settles labels in the usual Dijkstra-like fashion.
# The answer is the minimum A + B over the labels of
# vertex n, or -1 when it is unreachable.

import sys
from heapq import heappush, heappop

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it)
    m = next(it)
    adj = [[] for _ in range(n + 1)]
    for _ in range(m):
        x, y, a, b = next(it), next(it), next(it), next(it)
        adj[x].append((y, a, b))
        adj[y].append((x, a, b))
    front = [[] for _ in range(n + 1)]
    def insert(v, A, B):
        # returns True if (A, B) is new and non-dominated at v
        fr = front[v]
        for (x, y) in fr:
            if x <= A and y <= B:
                return False
        front[v] = [(x, y) for (x, y) in fr if not (A <= x and B <= y)]
        front[v].append((A, B))
        return True
    insert(1, 0, 0)
    pq = [(0, 1, 0, 0)]
    while pq:
        s, v, A, B = heappop(pq)
        if (A, B) not in front[v]:
            continue
        if v == n:
            print(s)
            return
        for w, a, b in adj[v]:
            na, nb = max(A, a), max(B, b)
            if insert(w, na, nb):
                heappush(pq, (na + nb, w, na, nb))
    print(-1)

solve()
