# APIO 2015 "Bali Sculptures".
# Partition into between A and B consecutive groups;
# MINIMISE the bitwise OR of the group sums.
# Case A == 1: build the answer mask bit by bit from
# the top. A mask X is feasible iff the row splits
# into at most B groups whose sums use only bits
# inside X ((sum & ~X) == 0), checked by a
# min-groups DP. Start from all bits set and drop
# every bit that keeps feasibility; processing bits
# from high to low yields the smallest feasible
# mask, which equals the minimum achievable OR.
# Case A >= 2: DP over (groups used, prefix length)
# storing achievable OR values, pruned to minimal
# elements: if x | y == x (y's bits contain x's),
# y is dominated and can be dropped.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N, A, B = next(it), next(it), next(it)
    Y = [next(it) for _ in range(N)]
    pre = [0] * (N + 1)
    for i in range(N):
        pre[i + 1] = pre[i] + Y[i]
    def seg(j, i):
        return pre[i] - pre[j]
    if A == 1:
        INF = float("inf")
        def feasible(X):
            dp = [INF] * (N + 1)
            dp[0] = 0
            for i in range(1, N + 1):
                for j in range(i - 1, -1, -1):
                    if not (seg(j, i) & ~X) and dp[j] + 1 < dp[i]:
                        dp[i] = dp[j] + 1
            return dp[N] <= B
        X = (1 << 41) - 1
        for bit in range(40, -1, -1):
            cand = X & ~(1 << bit)
            if feasible(cand):
                X = cand
        print(X)
        return
    def prune_min(vals):
        vals = sorted(set(vals), key=lambda v: bin(v).count("1"))
        keep = []
        for v in vals:
            if any(v | k == v for k in keep):
                continue
            keep.append(v)
        return keep
    dp = [dict() for _ in range(B + 1)]
    dp[0][0] = [0]
    for i in range(1, N + 1):
        for g in range(1, B + 1):
            acc = []
            for j in range(i - 1, -1, -1):
                if j in dp[g - 1]:
                    v = seg(j, i)
                    for o in dp[g - 1][j]:
                        acc.append(o | v)
            if acc:
                dp[g][i] = prune_min(acc)
    ans = None
    for g in range(A, B + 1):
        if N in dp[g]:
            m = min(dp[g][N])
            ans = m if ans is None else min(ans, m)
    print(ans)

solve()
