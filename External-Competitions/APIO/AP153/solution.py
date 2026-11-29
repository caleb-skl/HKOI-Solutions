# APIO 2015 "Palembang Bridges".
# Same-side citizens contribute |S - T| regardless.
# A cross citizen with endpoints l <= r using a
# bridge at x travels |S - x| + 1 + |x - T|: the +1
# is the river crossing itself, paid once per cross
# citizen whichever bridge is used. The rest equals
# (r - l) + 2 * dist(x, [l, r]), so minimise the sum
# of distances from the chosen bridge points to the
# citizens' intervals. With one bridge the optimum
# is a median of all endpoints. With two bridges
# there is an optimum where citizens split into two
# groups by interval midpoint; prefix/suffix
# one-bridge costs give the best split.

import sys

def solve():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    K = int(next(it))
    N = int(next(it))
    base = 0
    cross = []
    for _ in range(N):
        P = next(it).decode()
        S = int(next(it))
        Q = next(it).decode()
        T = int(next(it))
        if P == Q:
            base += abs(S - T)
        else:
            l, r = (S, T) if S <= T else (T, S)
            base += r - l
            cross.append((l, r))
    cross.sort(key=lambda lr: (lr[0] + lr[1], lr[0]))
    n = len(cross)
    base += n  # one river crossing per cross citizen
    if n == 0:
        print(base)
        return
    def one_bridge_cost(items):
        if not items:
            return 0
        ends = sorted([v for (l, r) in items for v in (l, r)])
        x = ends[len(ends) // 2]
        tot = 0
        for (l, r) in items:
            tot += (abs(x - l) + abs(x - r) - (r - l)) // 2
        return tot
    if K == 1 or n == 1:
        print(base + 2 * one_bridge_cost(cross))
        return
    pre = [0] * (n + 1)
    for i in range(1, n + 1):
        pre[i] = one_bridge_cost(cross[:i])
    suf = [0] * (n + 1)
    for i in range(n - 1, -1, -1):
        suf[i] = one_bridge_cost(cross[i:])
    best = min(pre[i] + suf[i] for i in range(n + 1))
    print(base + 2 * best)

solve()
