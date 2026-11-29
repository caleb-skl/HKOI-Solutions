# APIO 2012 "Dispatching".
# For each ninja as manager, the best dispatch set
# inside the manager's subtree is the largest number
# of ninjas whose salaries fit the budget (dispatch
# the cheapest). Process bottom-up, merging salary
# multisets small-to-large (max-heaps), dropping the
# most expensive ninja whenever the running total
# exceeds the budget; each manager's candidate is
# (kept count) * (own leadership).

import sys
from heapq import heappush, heappop

sys.setrecursionlimit(1000000)

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it)
    budget = next(it)
    boss = [0] * (N + 1)
    cost = [0] * (N + 1)
    lead = [0] * (N + 1)
    children = [[] for _ in range(N + 1)]
    root = 1
    for i in range(1, N + 1):
        boss[i], cost[i], lead[i] = next(it), next(it), next(it)
        if boss[i] == 0:
            root = i
        else:
            children[boss[i]].append(i)
    order = []
    stack = [root]
    while stack:
        u = stack.pop()
        order.append(u)
        stack.extend(children[u])
    heaps = [None] * (N + 1)
    sums = [0] * (N + 1)
    ans = 0
    for u in reversed(order):
        h = []
        s = 0
        for v in children[u]:
            hv = heaps[v]
            if len(hv) > len(h):
                h, hv = hv, h
            s += sums[v]
            for x in hv:
                heappush(h, x)
            heaps[v] = None
        heappush(h, -cost[u])
        s += cost[u]
        while s > budget and h:
            s += heappop(h)  # removes the most expensive (most negative)
        heaps[u] = h
        sums[u] = s
        cand = len(h) * lead[u]
        if cand > ans:
            ans = cand
    print(ans)

solve()
