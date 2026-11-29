# APIO 2015 "Jakarta Skyscrapers".
# Doge i sits at floor B_i and jumps exactly +-P_i
# floors per jump. News at a floor can be handed to
# any doge based at that floor for free. Dijkstra
# over floors: when floor f is finalised, every doge
# based at f offers rides to f +- k*P_i at cost k.
# Answer is dist[B_1] (-1 if unreachable).

import sys
import heapq

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N, M = next(it), next(it)
    B = []
    P = []
    home = [[] for _ in range(N)]
    for i in range(M):
        b, p = next(it), next(it)
        B.append(b)
        P.append(p)
        home[b].append(p)
    INF = float("inf")
    dist = [INF] * N
    dist[B[0]] = 0
    pq = [(0, B[0])]
    while pq:
        d, f = heapq.heappop(pq)
        if d != dist[f]:
            continue
        if f == B[1]:
            break
        for p in home[f]:
            nf = f + p
            k = 1
            while nf < N:
                if d + k < dist[nf]:
                    dist[nf] = d + k
                    heapq.heappush(pq, (dist[nf], nf))
                nf += p
                k += 1
            nf = f - p
            k = 1
            while nf >= 0:
                if d + k < dist[nf]:
                    dist[nf] = d + k
                    heapq.heappush(pq, (dist[nf], nf))
                nf -= p
                k += 1
    print(-1 if dist[B[1]] == INF else dist[B[1]])

solve()
