# NOI 2014 "購票" (Buying Tickets).
# dist[v] = distance from the root (city 1).
# dp[1] = 0 and for v > 1:
#   dp[v] = q_v + p_v * dist[v] + min (dp[w] - p_v * dist[w])
# over ancestors w of v with dist[w] >= dist[v] - l_v
# (buy one ticket at v riding to w, then continue
# optimally). Cities are processed in input order
# (parents have smaller numbers), walking up the
# ancestor chain; the walk stops once ancestors are
# too far away. This is O(depth) per city.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it)
    t = next(it)
    f = [0] * (n + 1)
    sv = [0] * (n + 1)
    pv = [0] * (n + 1)
    qv = [0] * (n + 1)
    lv = [0] * (n + 1)
    for v in range(2, n + 1):
        f[v], sv[v], pv[v], qv[v], lv[v] = (next(it), next(it), next(it),
                                           next(it), next(it))
    dist = [0] * (n + 1)
    for v in range(2, n + 1):
        dist[v] = dist[f[v]] + sv[v]
    dp = [0] * (n + 1)
    out = []
    for v in range(2, n + 1):
        lo = dist[v] - lv[v]
        best = None
        w = f[v]
        # the ticket bought at v can also end at v itself? No: it must
        # move towards SZ; w ranges over proper ancestors. But riding
        # zero distance is never useful since q_v >= 0 and p_v >= 0,
        # except it could model "buy at v, alight at v" = useless.
        while True:
            val = dp[w] - pv[v] * dist[w]
            if best is None or val < best:
                best = val
            if w == 1 or dist[f[w]] < lo:
                break
            w = f[w]
        dp[v] = qv[v] + pv[v] * dist[v] + best
        out.append(str(dp[v]))
    sys.stdout.write("\n".join(out) + "\n")

solve()
