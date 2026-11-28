# IOI 2009 "Salesman" (HKOI version).
# Model (forced by the page's own sample -- see the README):
# fair i is an event at time T_i at location L_i. The
# salesman must be at L_i at time T_i to visit it, so visits
# happen in increasing T_i and consecutive visits i -> j
# need |L_i - L_j| <= T_j - T_i (speed 1). He may set out
# from S early enough to reach his first fair (the sample's
# first fair is 20 metres away with T = 2, so there is no
# start-time constraint), but every leg, including S -> first
# fair and last fair -> S, is paid: upstream at U per metre,
# downstream at D per metre. DP over fairs in time order:
# dp[i] = M_i + max(-leg(S, L_i), max over feasible j of
# dp[j] - leg(L_j, L_i)); answer = max(0, dp[i] - leg(L_i, S)).
# Feasibility |dL| <= dT is checked via p = L - T, q = L + T
# (p_i <= p_j and q_j <= q_i). This implementation is
# O(N^2); the stated limits would need a CDQ/segment-tree
# version of the same recurrence.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, U, D, S = data[0], data[1], data[2], data[3]
    vals = data[4:]
    fairs = []
    for i in range(n):
        fairs.append((vals[3 * i], vals[3 * i + 1], vals[3 * i + 2]))
    # merge fairs sharing (T, L): all can be visited together
    merged = {}
    for t, l, m in fairs:
        merged[(t, l)] = merged.get((t, l), 0) + m
    fairs = sorted((t, l, m) for (t, l), m in merged.items())
    n = len(fairs)
    T = [f[0] for f in fairs]
    L = [f[1] for f in fairs]
    M = [f[2] for f in fairs]
    P = [L[i] - T[i] for i in range(n)]
    Q = [L[i] + T[i] for i in range(n)]

    def leg(a, b):
        return (a - b) * U if b < a else (b - a) * D

    dp = [0] * n
    best = 0
    for i in range(n):
        cur = M[i] - leg(S, L[i])
        for j in range(i):
            if T[j] == T[i]:
                continue  # different location, same time: cannot chain
            if P[i] <= P[j] and Q[j] <= Q[i]:
                cand = dp[j] - leg(L[j], L[i]) + M[i]
                if cand > cur:
                    cur = cand
        dp[i] = cur
        best = max(best, cur - leg(L[i], S))
    print(best)

solve()
