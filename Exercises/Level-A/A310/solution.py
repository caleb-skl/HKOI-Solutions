import sys

MOD = 10 ** 9 + 7

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, K = data[0], data[1]
    a = data[2:2 + n]
    dp = [0] * (K + 1)
    dp[0] = 1
    for cap in a:
        # newdp[s] = sum_{0 <= t <= cap} dp[s - t]  (sliding window / prefix sums)
        pref = [0] * (K + 2)
        for s in range(K + 1):
            pref[s + 1] = (pref[s] + dp[s]) % MOD
        ndp = [0] * (K + 1)
        for s in range(K + 1):
            lo = s - cap
            if lo < 0:
                lo = 0
            ndp[s] = (pref[s + 1] - pref[lo]) % MOD
        dp = ndp
    print(dp[K] % MOD)

main()
