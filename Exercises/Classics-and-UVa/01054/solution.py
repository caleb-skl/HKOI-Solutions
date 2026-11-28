import sys

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    p = data[1:1 + n + 1]
    if n <= 1:
        print(0)
        return
    dp = [[0] * n for _ in range(n)]
    for span in range(2, n + 1):
        for i in range(n - span + 1):
            j = i + span - 1
            best = None
            for k in range(i, j):
                cost = dp[i][k] + dp[k + 1][j] + p[i] * p[k + 1] * p[j + 1]
                if best is None or cost < best:
                    best = cost
            dp[i][j] = best
    print(dp[0][n - 1])

main()
