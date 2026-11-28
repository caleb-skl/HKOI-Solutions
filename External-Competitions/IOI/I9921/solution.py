# IOI 1999 "Traffic Lights".
# Time-dependent Dijkstra: from a junction reached at
# time t, the earliest feasible departure along a road
# is the first time t' >= t at which both endpoint
# lights show the same colour (waiting is allowed, and
# arriving exactly at a colour change uses the new
# colour, which the half-open colour intervals below
# encode). Waiting makes the network FIFO, so Dijkstra
# gives earliest arrivals.

import sys
import heapq

def make_color(C, r, tB, tP):
    # returns f(t) -> 0 for blue, 1 for purple
    first = 0 if C == "B" else 1
    def color(t):
        if t < r:
            return first
        s = (t - r) % (tB + tP)
        if first == 0:  # blue first, then purple for tP, then blue...
            return 1 if s < tP else 0
        else:           # purple first, then blue for tB
            return 0 if s < tB else 1
    def next_change(t):
        if t < r:
            return r
        period = tB + tP
        s = (t - r) % period
        if first == 0:
            seg = tP if s < tP else period
        else:
            seg = tB if s < tB else period
        return t + (seg - s)
    return color, next_change

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    it = iter(data)
    N = int(next(it))
    M = int(next(it))
    lights = []
    for _ in range(N):
        C = next(it)
        r = int(next(it))
        tB = int(next(it))
        tP = int(next(it))
        lights.append(make_color(C, r, tB, tP))
    adj = [[] for _ in range(N)]
    for _ in range(M):
        u = int(next(it)) - 1
        v = int(next(it)) - 1
        w = int(next(it))
        adj[u].append((v, w))
        adj[v].append((u, w))
    def earliest_departure(u, v, t):
        cu, nu = lights[u]
        cv, nv = lights[v]
        while True:
            if cu(t) == cv(t):
                return t
            t = min(nu(t), nv(t))
    INF = float("inf")
    dist = [INF] * N
    parent = [-1] * N
    dist[0] = 0
    pq = [(0, 0)]
    while pq:
        t, u = heapq.heappop(pq)
        if t > dist[u]:
            continue
        if u == N - 1:
            break
        for v, w in adj[u]:
            arr = earliest_departure(u, v, t) + w
            if arr < dist[v]:
                dist[v] = arr
                parent[v] = u
                heapq.heappush(pq, (arr, v))
    if dist[N - 1] == INF:
        print(-1)
        return
    path = []
    u = N - 1
    while u != -1:
        path.append(u + 1)
        u = parent[u]
    path.reverse()
    sys.stdout.write(f"{dist[N - 1]}\n" + " ".join(map(str, path)) + "\n")

solve()
