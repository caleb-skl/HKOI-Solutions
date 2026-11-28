import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    A = [0] + data[2:2 + n]
    NEG = float("-inf")
    dp = [NEG] * (n + 1)
    dp[1] = A[1]
    dq = deque([1])  # candidate previous indices, decreasing dp value
    for i in range(2, n + 1):
        # Drop candidates that fell out of the window [i - m, i - 1].
        while dq and dq[0] < i - m:
            dq.popleft()
        dp[i] = A[i] + dp[dq[0]]
        # Insert i as a candidate for later positions.
        while dq and dp[dq[-1]] <= dp[i]:
            dq.pop()
        dq.append(i)
    print(dp[n])

main()
