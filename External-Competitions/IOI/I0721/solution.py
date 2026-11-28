# IOI 2007 "Miners".
# DP over the shipment sequence; the state is the last two
# shipment types received by each mine (0 = none yet). Adding
# a shipment of type t to a mine with history (a, b) yields
# as many units as there are distinct types among the
# nonzero entries of {a, b, t} (1, 2 or 3 by the rules).

import sys

def solve():
    lines = sys.stdin.read().splitlines()
    if not lines:
        return
    n = int(lines[0])
    s = lines[1].strip() if len(lines) > 1 else ""
    typ = {"M": 1, "F": 2, "B": 3}
    seq = [typ[ch] for ch in s[:n]]
    # history code: a*4 + b, a = second last, b = last (0 = none)
    trans = [[None] * 4 for _ in range(16)]
    for h in range(16):
        a, b = divmod(h, 4)
        for t in (1, 2, 3):
            gain = len({x for x in (a, b, t) if x})
            trans[h][t] = (b * 4 + t, gain)
    NEG = -10 ** 9
    dp = [NEG] * 256
    dp[0] = 0
    for t in seq:
        ndp = [NEG] * 256
        for h1 in range(16):
            t1, g1 = trans[h1][t]
            base1 = h1 * 16
            for h2 in range(16):
                v = dp[base1 + h2]
                if v == NEG:
                    continue
                t2, g2 = trans[h2][t]
                nv = v + g1
                idx = t1 * 16 + h2
                if nv > ndp[idx]:
                    ndp[idx] = nv
                nv = v + g2
                idx = h1 * 16 + t2
                if nv > ndp[idx]:
                    ndp[idx] = nv
        dp = ndp
    print(max(dp))

solve()
