# NOI 2014 "起床困難綜合症" (Getting-Up Difficulty
# Syndrome). The gates act bitwise, so each bit of the
# initial value evolves independently: precompute, for
# every bit position, what the whole gate chain does
# to a 0 and to a 1 there. Then choose the bits of x
# greedily from the most significant bit down: a bit
# may be set only if the prefix built so far can still
# stay <= m; among the feasible choices prefer the one
# making the output bit 1, and on a tie prefer the
# choice that keeps more freedom (clearing a bit that
# m has set makes the rest free).

import sys

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    ops = []
    for _ in range(n):
        op = next(it)
        t = int(next(it))
        ops.append((op, t))
    MAXB = 31
    zero = []
    one = []
    for b in range(MAXB):
        z, o = 0, 1
        for op, t in ops:
            tb = (t >> b) & 1
            if op == "AND":
                z &= tb
                o &= tb
            elif op == "OR":
                z |= tb
                o |= tb
            else:
                z ^= tb
                o ^= tb
        zero.append(z)
        one.append(o)
    x = 0
    tight = True
    for b in range(MAXB - 1, -1, -1):
        mb = (m >> b) & 1
        # candidate choices for x_b
        choices = []
        if tight:
            choices = [0] if mb == 0 else [0, 1]
        else:
            choices = [0, 1]
        best = None
        for c in choices:
            outb = one[b] if c else zero[b]
            ntight = tight and (c == mb)
            # prefer output bit 1; tie-break: loose beats tight, then smaller c
            key = (outb, 0 if ntight else 1)
            if best is None or key > best[0]:
                best = (key, c, ntight)
        _, c, tight = best
        if c:
            x |= 1 << b
    ans = 0
    for b in range(MAXB):
        if (x >> b) & 1:
            ans |= one[b] << b
        else:
            ans |= zero[b] << b
    print(ans)

solve()
