# NOI 2014 "Random Number Generator".
# Part 1: simulate the permutation. x_i follows the
# quadratic recurrence mod d; T starts as 1..K
# (K = N*M); for i = 1..K swap positions i and
# (x_i mod i) + 1; then apply the Q extra swaps.
# Part 2: fill the board row by row and find the
# right/down path from the top-left to the
# bottom-right corner whose sorted list of visited
# values is lexicographically smallest. Comparing
# sorted lists lexicographically is the same as
# comparing their value-count vectors (count of each
# value, taken in increasing value order, larger
# count first at the first difference), and adding a
# common continuation preserves that order, so a DP
# over board cells keeping the best count vector of
# each partial path is exact.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    x0, a, b, c, d = next(it), next(it), next(it), next(it), next(it)
    N, M, Q = next(it), next(it), next(it)
    swaps = [(next(it), next(it)) for _ in range(Q)]
    K = N * M
    T = list(range(1, K + 1))
    x = x0
    for i in range(1, K + 1):
        x = (a * x * x + b * x + c) % d
        j = x % i + 1
        T[i - 1], T[j - 1] = T[j - 1], T[i - 1]
    for (u, v) in swaps:
        T[u - 1], T[v - 1] = T[v - 1], T[u - 1]
    board = [T[r * M:(r + 1) * M] for r in range(N)]
    dp = [[None] * M for _ in range(N)]
    for i in range(N):
        for j in range(M):
            v = board[i][j]
            if i == 0 and j == 0:
                base = (0,) * K
            else:
                cand = []
                if i > 0 and dp[i - 1][j] is not None:
                    cand.append(dp[i - 1][j])
                if j > 0 and dp[i][j - 1] is not None:
                    cand.append(dp[i][j - 1])
                base = max(cand)
            lst = list(base)
            lst[v - 1] += 1
            dp[i][j] = tuple(lst)
    final = dp[N - 1][M - 1]
    out = []
    for v in range(1, K + 1):
        out.extend([str(v)] * final[v - 1])
    sys.stdout.write(" ".join(out) + "\n")

solve()
