import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    A = [0] + data[1:1 + n]
    B = [0] + data[1 + n:1 + 2 * n]
    # dp[j] = min over i < j of dp[i] + B_i * A_j, with dp[1] = 0.
    # Each i gives a line y = B_i * x + dp[i]; slopes B_i are inserted in
    # strictly decreasing order and query points A_j increase, so a deque
    # convex hull trick gives O(1) amortised per operation.
    dp = [0] * (n + 1)
    hull = deque()  # lines (m, b) meaning y = m * x + b

    def bad(l1, l2, l3):
        # (b3 - b1) * (m1 - m2) <= (b2 - b1) * (m1 - m3) style check, all in
        # integers: l2 is unnecessary iff x(l1,l2) >= x(l2,l3), where
        # x(l_a, l_b) = (b_a - b_b) / (m_b - m_a) for decreasing slopes.
        (m1, b1), (m2, b2), (m3, b3) = l1, l2, l3
        # x12 >= x23  <=>  (b2 - b1) / (m1 - m2) >= (b3 - b2) / (m2 - m3)
        # denominators are positive because slopes strictly decrease.
        return (b2 - b1) * (m2 - m3) >= (b3 - b2) * (m1 - m2)

    def add_line(m, b):
        line = (m, b)
        while len(hull) >= 2 and bad(hull[-2], hull[-1], line):
            hull.pop()
        hull.append(line)

    def query(x):
        while len(hull) >= 2:
            m1, b1 = hull[0]
            m2, b2 = hull[1]
            if m1 * x + b1 >= m2 * x + b2:
                hull.popleft()
            else:
                break
        m, b = hull[0]
        return m * x + b

    add_line(B[1], dp[1])
    for j in range(2, n + 1):
        dp[j] = query(A[j])
        add_line(B[j], dp[j])
    print(dp[n])

main()
