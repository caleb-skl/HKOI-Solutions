import sys

COINS = (1, 4, 9, 16, 25)
LIMIT = 750  # see note

def main():
    x = int(sys.stdin.read().split()[0])
    # dp[v] = minimum coins to make v, for v up to LIMIT
    dp = [0] + [10 ** 9] * LIMIT
    for v in range(1, LIMIT + 1):
        for c in COINS:
            if c <= v and dp[v - c] + 1 < dp[v]:
                dp[v] = dp[v - c] + 1
    if x <= LIMIT:
        print(dp[x])
        return
    # Use k coins of $25 and make the rest (< 750) optimally.
    # In an optimal solution the non-$25 part is worth at most 24*(1+4+9+16) = 720,
    # so only the largest few values of k need to be tried.
    q = x // 25
    ans = None
    for k in range(max(0, q - 29), q + 1):
        rest = x - 25 * k
        if rest <= LIMIT:
            cand = k + dp[rest]
            if ans is None or cand < ans:
                ans = cand
    print(ans)

main()
