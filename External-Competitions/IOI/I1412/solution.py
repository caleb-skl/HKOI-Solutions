import sys
sys.setrecursionlimit(1 << 25)

# IOI 2014 "Wall". Range "raise to at least H" (op 1) and "lower to
# at most H" (op 2); output the final heights. Segment tree with a
# clamp tag: each node keeps (mn, mx) and a pending tag (lo, hi)
# meaning every value v in the segment becomes min(max(v, lo), hi).
# Tags compose, so both operations are range clamps.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); k = next(it)
    ops = [(next(it), next(it), next(it), next(it)) for _ in range(k)]
    size = 1
    while size < n:
        size *= 2
    INF = float("inf")
    mn = [0] * (2 * size)
    mx = [0] * (2 * size)
    tlo = [0] * (2 * size)
    thi = [INF] * (2 * size)
    def clamp(v, lo, hi):
        return lo if v < lo else (hi if v > hi else v)
    def apply(node, lo, hi):
        if lo <= tlo[node] and thi[node] <= hi:
            pass
        # compose: existing tag then new clamp
        nlo = clamp(tlo[node], lo, hi)
        nhi = clamp(thi[node], lo, hi)
        tlo[node], thi[node] = nlo, nhi
        mn[node] = clamp(mn[node], lo, hi)
        mx[node] = clamp(mx[node], lo, hi)
    def push(node):
        lo, hi = tlo[node], thi[node]
        if lo != 0 or hi != INF:
            apply(node * 2, lo, hi)
            apply(node * 2 + 1, lo, hi)
            tlo[node] = 0
            thi[node] = INF
    def update(node, nl, nr, l, r, lo, hi):
        if l <= nl and nr <= r:
            apply(node, lo, hi)
            return
        push(node)
        mid = (nl + nr) // 2
        if l < mid:
            update(node * 2, nl, mid, l, r, lo, hi)
        if r > mid:
            update(node * 2 + 1, mid, nr, l, r, lo, hi)
        mn[node] = min(mn[node * 2], mn[node * 2 + 1])
        mx[node] = max(mx[node * 2], mx[node * 2 + 1])
    for op, l, r, h in ops:
        if op == 1:
            update(1, 0, size, l, r + 1, h, INF)
        else:
            update(1, 0, size, l, r + 1, 0, h)
    # collect leaves
    res = [0] * n
    def collect(node, nl, nr):
        if nr - nl == 1:
            if nl < n:
                res[nl] = mn[node]
            return
        push(node)
        mid = (nl + nr) // 2
        collect(node * 2, nl, mid)
        collect(node * 2 + 1, mid, nr)
    collect(1, 0, size)
    sys.stdout.write("\n".join(map(str, res)))

solve()
