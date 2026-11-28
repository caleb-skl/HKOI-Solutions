import sys

def solve_one(M, lens):
    n = len(lens)
    INF = float("inf")
    dp = [INF] * (n + 1)
    dp[0] = 0
    prefix = [0] * (n + 1)
    for i in range(n):
        prefix[i + 1] = prefix[i] + lens[i]
    for i in range(1, n + 1):
        for j in range(i - 1, -1, -1):
            length = prefix[i] - prefix[j] + (i - j - 1)
            if length > M:
                break
            cand = dp[j] + (M - length) ** 2
            if cand < dp[i]:
                dp[i] = cand
    return dp[n]

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        M = data[i]
        N = data[i + 1]
        if M == 0 and N == 0:
            break
        lens = data[i + 2:i + 2 + N]
        if len(lens) < N:
            break
        out.append(str(solve_one(M, lens)))
        i += 2 + N
    sys.stdout.write("\n".join(out))

main()
