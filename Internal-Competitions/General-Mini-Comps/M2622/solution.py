import sys
from collections import deque


def min_pad(N, V, P):
    pref = [0] * (N + 1)
    for i in range(N):
        pref[i + 1] = pref[i] + P[i]
    INF = float("inf")
    dp = [INF] * (N + 1)
    dp[0] = 0
    deqs = [deque() for _ in range(16)]
    deqs[0].append(0)
    left = 0
    for i in range(1, N + 1):
        while pref[left] < pref[i] - V:
            dq = deqs[pref[left] % 16]
            if dq and dq[0] == left:
                dq.popleft()
            left += 1
        mi = pref[i] % 16
        best = INF
        for r in range(16):
            dq = deqs[r]
            if dq:
                cand = dp[dq[0]] + ((r - mi) % 16)
                if cand < best:
                    best = cand
        dp[i] = best
        r = pref[i] % 16
        dq = deqs[r]
        while dq and dp[dq[-1]] >= dp[i]:
            dq.pop()
        dq.append(i)
    return dp[N]


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    N, V = data[0], data[1]
    P = data[2:2 + N]
    print(min_pad(N, V, P))


if __name__ == "__main__":
    solve()
