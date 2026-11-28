import sys

# IOI 2015 "Boxes with Souvenirs" (HKOI version). Teams sit in
# sections of a circle of length L; Aman starts at section 0 with all
# the souvenirs, carries at most K at a time, moves one section per
# second in either direction, and must return to section 0 at the
# end. A trip serving a set S of teams costs min(L, 2 * (L - g)),
# where g is the largest gap between consecutive points of S + {0}
# on the circle: either loop the whole circle, or leave the largest
# gap untraversed and walk the remaining arc out and back.
#
# Split the teams by their nearer side (clockwise distance p or
# counterclockwise distance L - p). Serving the farthest remaining
# teams first is optimal, giving a DP over (i, j) = how many of the
# farthest clockwise / counterclockwise teams are already served; a
# trip takes s from one side and t from the other (s + t <= K) and
# costs min(L, 2 * (a + b)) with a, b the farthest distances it
# reaches on the two sides. Verified against brute-force subset DP
# on random small instances.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); K = next(it); L = next(it)
    cw = []
    ccw = []
    for _ in range(n):
        p = next(it)
        if p == 0:
            continue
        if p <= L - p:
            cw.append(p)
        else:
            ccw.append(L - p)
    cw.sort(reverse=True)
    ccw.sort(reverse=True)
    P, Q = len(cw), len(ccw)
    INF = float("inf")
    dp = [[INF] * (Q + 1) for _ in range(P + 1)]
    dp[0][0] = 0
    for i in range(P + 1):
        for j in range(Q + 1):
            cur = dp[i][j]
            if cur == INF:
                continue
            for s in range(K + 1):
                if i + s > P:
                    break
                for t in range(K + 1 - s):
                    if s == 0 and t == 0:
                        continue
                    if j + t > Q:
                        break
                    a = cw[i] if s > 0 else 0
                    b = ccw[j] if t > 0 else 0
                    c = 2 * (a + b)
                    if c > L:
                        c = L
                    if dp[i + s][j + t] > cur + c:
                        dp[i + s][j + t] = cur + c
    print(dp[P][Q])

solve()
