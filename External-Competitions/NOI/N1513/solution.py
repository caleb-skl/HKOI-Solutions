# NOI 2015 "壽司晚宴" (Sushi Dinner).
# Values 2..n. Only cross pairs (one value eaten by G,
# one by W) must be coprime. Factor each value into
# its primes <= 19 (there are 8; every value <= 500 has
# at most one prime factor > 19, since 23*23 > 500) and
# a possible large prime remainder. Values sharing a
# large prime form a group that must go entirely to
# one person (or neither). DP over disjoint mask pairs
# (mask of G, mask of W) processes one group at a
# time: the group is skipped, added to G, or added to
# W (the last two via item-by-item passes from the
# pre-group table). All arithmetic mod p.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, p = data[0], data[1]
    small = [2, 3, 5, 7, 11, 13, 17, 19]
    groups = {}
    for v in range(2, n + 1):
        x = v
        mask = 0
        for i, pr in enumerate(small):
            if x % pr == 0:
                mask |= 1 << i
                while x % pr == 0:
                    x //= pr
        key = x if x > 1 else -v  # remainder-1 values are independent
        groups.setdefault(key, []).append(mask)
    dp = {(0, 0): 1 % p}
    for masks in groups.values():
        base = dp
        tg = dict(base)
        for m in masks:
            for (g, w), val in list(tg.items()):
                if w & m == 0:
                    key = (g | m, w)
                    tg[key] = (tg.get(key, 0) + val) % p
        tw = dict(base)
        for m in masks:
            for (g, w), val in list(tw.items()):
                if g & m == 0:
                    key = (g, w | m)
                    tw[key] = (tw.get(key, 0) + val) % p
        ndp = {}
        for src, sgn in ((tg, 1), (tw, 1), (base, -1)):
            for key, val in src.items():
                ndp[key] = (ndp.get(key, 0) + sgn * val) % p
        dp = {k: v for k, v in ndp.items() if v}
    print(sum(dp.values()) % p)

solve()
