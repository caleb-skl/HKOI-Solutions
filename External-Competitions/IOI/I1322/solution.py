import sys
import heapq

# IOI 2013 "Robots" (HKOI version, stdin/stdout). Use ALL the
# robots; assign every toy to a robot that can carry it (a weak
# robot takes toys with weight < its limit, a small robot toys with
# size < its limit). Minimise the maximum number of toys carried by
# any robot; output that minimum, or -1 if some toy can be carried
# by no robot. (The HKOI page phrases the goal as "the smallest
# possible number of robots needed" with a capacity of 3, which is
# inconsistent with its own samples -- with 10 toys and capacity 3,
# 3 robots could carry at most 9; the samples match the original
# IOI objective above: sample 1's answer 3 is the smallest possible
# maximum load.)
#
# Feasibility for a candidate load C uses the standard greedy:
# weakest weak robots first -- each collects every untaken toy it
# can carry and keeps up to C of them, discarding the ones with the
# largest sizes last (it takes the toys that are hardest for the
# small robots); then weakest small robots likewise keep the toys
# with the largest weights.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    A = next(it); B = next(it); T = next(it)
    X = sorted(next(it) for _ in range(A))
    Y = sorted(next(it) for _ in range(B))
    W = []
    Sz = []
    for _ in range(T):
        W.append(next(it)); Sz.append(next(it))
    if T == 0:
        print(0)
        return
    maxx = X[-1] if X else 0
    maxy = Y[-1] if Y else 0
    for i in range(T):
        if W[i] >= maxx and Sz[i] >= maxy:
            print(-1)
            return
    by_w = sorted(range(T), key=lambda i: W[i])
    by_s = sorted(range(T), key=lambda i: Sz[i])

    def feasible(C):
        taken = bytearray(T)
        left = T
        # weak robots, weakest first
        heap = []  # max-heap by size via negative min-heap
        idx = 0
        for x in X:
            while idx < T and W[by_w[idx]] < x:
                i = by_w[idx]
                if not taken[i]:
                    heapq.heappush(heap, (-Sz[i], i))
                idx += 1
            take = C
            while heap and take > 0:
                _, i = heapq.heappop(heap)
                if taken[i]:
                    continue
                taken[i] = 1
                left -= 1
                take -= 1
            # toys left in the heap stay available for later robots;
            # but a stronger weak robot re-adds nothing (idx moved),
            # and leftover heap toys remain in the heap -- correct.
        if left == 0:
            return True
        heap = []
        idx = 0
        for y in Y:
            while idx < T and Sz[by_s[idx]] < y:
                i = by_s[idx]
                if not taken[i]:
                    heapq.heappush(heap, (-W[i], i))
                idx += 1
            take = C
            while heap and take > 0:
                _, i = heapq.heappop(heap)
                if taken[i]:
                    continue
                taken[i] = 1
                left -= 1
                take -= 1
        return left == 0

    lo, hi = 0, T
    while lo < hi:
        mid = (lo + hi) // 2
        if feasible(mid):
            hi = mid
        else:
            lo = mid + 1
    print(lo)

solve()
