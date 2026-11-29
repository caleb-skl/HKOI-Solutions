# APIO 2010 "Commando".
# dp[i] = best value for the first i units
#   = max over j < i of dp[j] + a (S_i - S_j)^2 + b (S_i - S_j) + c
# with S the prefix sums. Expanding gives lines in
# x = S_i: slope m_j = -2a S_j (increasing in j since
# a < 0 and S increases) and intercept
# dp[j] + a S_j^2 - b S_j. Queries have increasing x,
# so a monotone convex hull trick with a deque is
# O(n).

import sys
from collections import deque

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it)
    a, b, c = next(it), next(it), next(it)
    xs = [next(it) for _ in range(n)]
    S = [0] * (n + 1)
    for i in range(n):
        S[i + 1] = S[i] + xs[i]
    # line: y = m x + k ; intersection x-coords as fractions
    dq = deque()
    def bad(l1, l2, l3):
        # (k3 - k1)(m1 - m2) vs (k2 - k1)(m1 - m3) style cross multiply:
        # l2 is unnecessary iff x12 >= x23 (for max, increasing slopes)
        # x12 = (k2 - k1) / (m1 - m2); x23 = (k3 - k2) / (m2 - m3)
        return (l2[1] - l1[1]) * (l2[0] - l3[0]) >= (l3[1] - l2[1]) * (l1[0] - l2[0])
    def add_line(m, k):
        nl = (m, k)
        while len(dq) >= 2 and bad(dq[-2], dq[-1], nl):
            dq.pop()
        dq.append(nl)
    def query(x):
        while len(dq) >= 2:
            m1, k1 = dq[0]
            m2, k2 = dq[1]
            if m1 * x + k1 <= m2 * x + k2:
                dq.popleft()
            else:
                break
        m, k = dq[0]
        return m * x + k
    dp0 = 0
    add_line(-2 * a * S[0], dp0 + a * S[0] * S[0] - b * S[0])
    dpi = 0
    for i in range(1, n + 1):
        x = S[i]
        dpi = a * x * x + b * x + c + query(x)
        if i < n:
            add_line(-2 * a * S[i], dpi + a * S[i] * S[i] - b * S[i])
    print(dpi)

solve()
