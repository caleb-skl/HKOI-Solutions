import sys
from bisect import bisect_left, bisect_right
from collections import Counter

def main():
    parts = sys.stdin.read().split()
    if len(parts) < 2:
        return
    s = parts[0].strip()
    m = parts[1].strip()
    total = Counter(s)
    need = Counter(m)
    digits = "0123456789"
    keep = {}
    for d in digits:
        keep[d] = max(0, total.get(d, 0) - need.get(d, 0))
    occ = {d: [] for d in digits}
    for i, ch in enumerate(s):
        occ[ch].append(i)
    res = []
    pos = 0
    remaining = sum(keep.values())
    while remaining > 0:
        placed = False
        for d in "9876543210":
            if keep[d] <= 0:
                continue
            lst = occ[d]
            k = bisect_left(lst, pos)
            if k >= len(lst):
                continue
            p = lst[k]
            ok = True
            for e in digits:
                ke = keep[e] - (1 if e == d else 0)
                if ke > 0:
                    cnt_after = len(occ[e]) - bisect_right(occ[e], p)
                    if ke > cnt_after:
                        ok = False
                        break
            if ok:
                res.append(d)
                keep[d] -= 1
                pos = p + 1
                remaining -= 1
                placed = True
                break
        if not placed:
            break
    sys.stdout.write("".join(res))

main()
