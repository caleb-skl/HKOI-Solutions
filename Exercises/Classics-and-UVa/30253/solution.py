import sys
from math import comb

MAXN = 30

def compute():
    # a[n]: all two-terminal series-parallel networks with n edges.
    # s[n]: those whose top composition is a series composition of >= 2
    # blocks (by symmetry the same count as parallel-top networks).
    # b[m] = a[m] - s[m]: networks that are not series-top (single edge or
    # parallel-top); series-top networks are multisets of >= 2 b-blocks.
    a = [0] * (MAXN + 1)
    s = [0] * (MAXN + 1)
    b = [0] * (MAXN + 1)
    for n in range(1, MAXN + 1):
        # multisets of blocks with sizes < n (a block of size n alone would
        # be a singleton, which is excluded anyway)
        # dp[k][t] = number of multisets of exactly k blocks totalling t edges
        dp = [[0] * (n + 1) for _ in range(n + 1)]
        dp[0][0] = 1
        for m in range(1, n):
            if b[m] == 0:
                continue
            ndp = [row[:] for row in dp]
            for k in range(n + 1):
                for t in range(n + 1):
                    if dp[k][t] == 0:
                        continue
                    j = 1
                    while t + j * m <= n and k + j <= n:
                        ndp[k + j][t + j * m] += dp[k][t] * comb(b[m] + j - 1, j)
                        j += 1
            dp = ndp
        s[n] = sum(dp[k][n] for k in range(2, n + 1))
        a[n] = (1 if n == 1 else 0) + 2 * s[n]
        b[n] = a[n] - s[n]
    return a

A = compute()

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    for n in data:
        if 1 <= n <= MAXN:
            out.append(str(A[n]))
    sys.stdout.write("\n".join(out))

main()
