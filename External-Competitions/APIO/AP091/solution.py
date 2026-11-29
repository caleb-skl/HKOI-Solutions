# APIO 2009 "Digging for Oil".
# Block sums of every K x K square come from a 2D
# prefix sum. For three disjoint squares, either two
# parallel lines separate them into three strips, or
# one line separates one square from the other two
# and a perpendicular line separates those two
# (guillotine arrangements; three equal squares have
# no other configuration). Enumerate: three
# horizontal strips, three vertical strips, and all
# T-arrangements (split off one square by a line,
# then split the remaining region perpendicularly).

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N, M, K = next(it), next(it), next(it)
    g = [[next(it) for _ in range(M)] for _ in range(N)]
    ps = [[0] * (M + 1) for _ in range(N + 1)]
    for i in range(N):
        row = 0
        for j in range(M):
            row += g[i][j]
            ps[i + 1][j + 1] = ps[i][j + 1] + row
    def rect(r1, c1, r2, c2):  # [r1, r2) x [c1, c2)
        return ps[r2][c2] - ps[r1][c2] - ps[r2][c1] + ps[r1][c1]
    # block sum with top-left (i, j)
    B = [[rect(i, j, i + K, j + K) for j in range(M - K + 1)]
         for i in range(N - K + 1)]
    NEG = float("-inf")
    def best_in(r1, c1, r2, c2):
        # best block fully inside rows [r1, r2), cols [c1, c2)
        best = NEG
        for i in range(r1, r2 - K + 1):
            row = B[i]
            for j in range(c1, c2 - K + 1):
                if row[j] > best:
                    best = row[j]
        return best
    def pair_h(r1, c1, r2, c2):
        # two blocks in the region separated by a horizontal line
        best = NEG
        for h in range(r1 + K, r2 - K + 1):
            a = best_in(r1, c1, h, c2)
            b = best_in(h, c1, r2, c2)
            if a != NEG and b != NEG:
                best = max(best, a + b)
        return best
    def pair_v(r1, c1, r2, c2):
        best = NEG
        for v in range(c1 + K, c2 - K + 1):
            a = best_in(r1, c1, r2, v)
            b = best_in(r1, v, r2, c2)
            if a != NEG and b != NEG:
                best = max(best, a + b)
        return best
    ans = NEG
    # three horizontal strips
    for h1 in range(K, N - 2 * K + 1):
        a = best_in(0, 0, h1, M)
        for h2 in range(h1 + K, N - K + 1):
            b = best_in(h1, 0, h2, M)
            c = best_in(h2, 0, N, M)
            if a != NEG and b != NEG and c != NEG:
                ans = max(ans, a + b + c)
    # three vertical strips
    for v1 in range(K, M - 2 * K + 1):
        a = best_in(0, 0, N, v1)
        for v2 in range(v1 + K, M - K + 1):
            b = best_in(0, v1, N, v2)
            c = best_in(0, v2, N, M)
            if a != NEG and b != NEG and c != NEG:
                ans = max(ans, a + b + c)
    # T arrangements: one block split off horizontally, pair below/above
    # separated vertically; and the symmetric cases.
    for h in range(K, N - K + 1):
        top1 = best_in(0, 0, h, M)
        bot1 = best_in(h, 0, N, M)
        p_bot = pair_v(h, 0, N, M)
        p_top = pair_v(0, 0, h, M)
        if top1 != NEG and p_bot != NEG:
            ans = max(ans, top1 + p_bot)
        if bot1 != NEG and p_top != NEG:
            ans = max(ans, bot1 + p_top)
    for v in range(K, M - K + 1):
        left1 = best_in(0, 0, N, v)
        right1 = best_in(0, v, N, M)
        p_right = pair_h(0, v, N, M)
        p_left = pair_h(0, 0, N, v)
        if left1 != NEG and p_right != NEG:
            ans = max(ans, left1 + p_right)
        if right1 != NEG and p_left != NEG:
            ans = max(ans, right1 + p_left)
    print(ans)

solve()
