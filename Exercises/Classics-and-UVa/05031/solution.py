import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 3:
        return
    N, K, M = data[0], data[1], data[2]
    if M == 1:
        print(" ".join([str(N)] + ["0"] * (K - 1)))
        return
    B = 0
    while (B + 1) ** M <= N:
        B += 1
    powers = [b ** M for b in range(B + 1)]
    # dp[k][b]: bitmask of sums achievable with exactly k powers, bases <= b (bit s set)
    dp = [[0] * (B + 1) for _ in range(K + 1)]
    for b in range(B + 1):
        dp[0][b] = 1  # sum 0 with 0 powers
    for k in range(K + 1):
        dp[k][0] = 1  # sum 0 with k zero terms (base 0 only)
    for b in range(1, B + 1):
        p = powers[b]
        for k in range(K + 1):
            dp[k][b] = dp[k][b - 1]
        for k in range(1, K + 1):
            dp[k][b] |= dp[k - 1][b] << p
    mask_all = (1 << (N + 1)) - 1
    if not (dp[K][B] >> N) & 1:
        print("NO SOLUTION")
        return
    res = []
    s = N
    k = K
    b = B
    while k > 0 and b >= 1:
        if (dp[k][b - 1] >> s) & 1:
            b -= 1
        else:
            res.append(b)
            s -= powers[b]
            k -= 1
    while len(res) < K:
        res.append(0)
    print(" ".join(map(str, res)))

main()
