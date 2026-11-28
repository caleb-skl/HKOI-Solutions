import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    m = data[0]
    n = data[1]
    den = data[2:2 + n]
    INF = float("inf")
    # dp[i][x]: min coins for amount x using denominations i..n-1
    dp = [[INF] * (m + 1) for _ in range(n + 1)]
    dp[n][0] = 0
    for i in range(n - 1, -1, -1):
        v = den[i]
        row = dp[i]
        nxt = dp[i + 1]
        for x in range(m + 1):
            best = nxt[x]
            if x >= v and row[x - v] + 1 < best:
                best = row[x - v] + 1
            row[x] = best
    if dp[0][m] == INF:
        print(-1)
        return
    counts = []
    rem = m
    for i in range(n):
        v = den[i]
        k = rem // v
        while k > 0 and dp[i + 1][rem - k * v] != dp[i][rem] - k:
            k -= 1
        counts.append(k)
        rem -= k * v
    out = [str(dp[0][m])] + [str(c) for c in counts]
    sys.stdout.write("\n".join(out))

main()
