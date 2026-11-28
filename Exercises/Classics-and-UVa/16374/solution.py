import sys
from bisect import bisect_right

class BIT:
    def __init__(self, n):
        self.n = n
        self.bit = [0] * (n + 1)
    def add(self, i, val):
        i += 1
        while i <= self.n:
            self.bit[i] += val
            i += i & -i
    def sum(self, i):
        # sum of indices < i
        s = 0
        while i > 0:
            s += self.bit[i]
            i -= i & -i
        return s

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    N = data[0]
    M = data[1]
    idx = 2
    pts = []
    for _ in range(M):
        i, j, d = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        pts.append((i + j, i - j, d))
    Q = data[idx]
    idx += 1
    queries = []
    for _ in range(Q):
        x, y, k = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        queries.append((x, y, k))
    # aggregate duplicate points
    agg = {}
    for u, v, d in pts:
        agg[(u, v)] = agg.get((u, v), 0) + d
    points = [(u, v, d) for (u, v), d in agg.items()]
    vs = sorted(set(v for _, v, _ in points))
    v_index = {v: i for i, v in enumerate(vs)}
    points.sort(key=lambda t: t[0])
    # prefix queries: F(qid, X, Y, sign): sum of points with u <= X and v <= Y
    subs = []
    for qi, (x, y, k) in enumerate(queries):
        u0 = x + y
        v0 = x - y
        for X, Y, sign in ((u0 + k, v0 + k, 1), (u0 - k - 1, v0 + k, -1),
                           (u0 + k, v0 - k - 1, -1), (u0 - k - 1, v0 - k - 1, 1)):
            subs.append((X, Y, sign, qi))
    subs.sort(key=lambda t: t[0])
    ans = [0] * Q
    bit = BIT(len(vs))
    p = 0
    for X, Y, sign, qi in subs:
        while p < len(points) and points[p][0] <= X:
            bit.add(v_index[points[p][1]], points[p][2])
            p += 1
        cnt = bisect_right(vs, Y)
        ans[qi] += sign * bit.sum(cnt)
    sys.stdout.write("\n".join(map(str, ans)))

main()
