# IOI 2009 "Hiring" (HKOI version).
# Worker j must be paid rho * Q_j for a common rate rho, and
# rho >= S_j / Q_j for every hired worker. For a hired set A
# whose maximum ratio is r = max S_j/Q_j, the cheapest legal
# pay is r * (sum of Q_j over A). Two passes over the
# candidates sorted by ratio:
#  1. a max-heap sweep finds the maximum number K hireable;
#  2. a second sweep takes each candidate as the maximum-
#     ratio member of the set, combines it with the K-1
#     smallest Q's among the cheaper-ratio candidates, and
#     keeps the cheapest feasible K-set, breaking ties by the
#     lexicographically smallest sorted index list.

import sys
import heapq
from fractions import Fraction

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, W = data[0], data[1]
    vals = data[2:]
    S = [vals[2 * i] for i in range(n)]
    Q = [vals[2 * i + 1] for i in range(n)]
    ratio = [Fraction(S[i], Q[i]) for i in range(n)]
    order = sorted(range(n), key=lambda i: (ratio[i], i))

    # pass 1: maximum count K (max-heap of Q via negatives)
    heap = []
    sumq = 0
    K = 0
    for i in order:
        heapq.heappush(heap, -Q[i])
        sumq += Q[i]
        if ratio[i] * sumq > W:
            sumq += heapq.heappop(heap)
        if len(heap) > K:
            K = len(heap)

    if K == 0:
        print(0)
        print()
        return

    # pass 2: pool = the K-1 smallest Q's among earlier
    # candidates; entries (-Q, -index, index) in a min-heap,
    # so popping evicts the largest Q (largest index on ties).
    pool = []
    poolsum = 0
    best = None
    for i in order:
        if len(pool) == K - 1:
            cost = ratio[i] * (poolsum + Q[i])
            if cost <= W:
                idxs = tuple(sorted([e[2] for e in pool] + [i]))
                cand = (cost, tuple(x + 1 for x in idxs))
                if best is None or cand < best:
                    best = cand
        heapq.heappush(pool, (-Q[i], -i, i))
        poolsum += Q[i]
        if len(pool) > K - 1:
            e = heapq.heappop(pool)
            poolsum += e[0]  # e[0] = -Q of the evicted member
    print(K)
    print(" ".join(map(str, best[1])))

solve()
