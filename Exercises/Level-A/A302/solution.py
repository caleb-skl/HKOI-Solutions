import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    idx = 2
    buttons = []
    for _ in range(m):
        k = data[idx]
        idx += 1
        mask = 0
        for _ in range(k):
            mask |= 1 << (data[idx] - 1)
            idx += 1
        buttons.append(mask)
    INF = 10 ** 9
    size = 1 << n
    dp = [INF] * size
    dp[0] = 0
    for b in buttons:
        # 0/1 knapsack over XOR: each button used at most once.
        for mask in range(size):
            nm = mask ^ b
            if dp[mask] + 1 < dp[nm]:
                dp[nm] = dp[mask] + 1
    ans = dp[size - 1]
    print(ans if ans < INF else "impossible")

main()
