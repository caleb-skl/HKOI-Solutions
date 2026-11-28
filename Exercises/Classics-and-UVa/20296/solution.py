import sys
from itertools import permutations

def solve_one(target, letters):
    vals = sorted({ord(ch) - 64 for ch in letters}, reverse=True)
    sq = {v: v * v for v in vals}
    cu = {v: v ** 3 for v in vals}
    # map (z^5 - y^4) -> list of (y, z) pairs, lexicographically descending
    tails = {}
    for y in vals:
        for z in vals:
            if z == y:
                continue
            tails.setdefault(z ** 5 - y ** 4, []).append((y, z))
    for key in tails:
        tails[key].sort(reverse=True)
    for v, w, x in permutations(vals, 3):
        need = target - (v - sq[w] + cu[x])
        for y, z in tails.get(need, ()):
            if y != v and y != w and y != x and z != v and z != w and z != x:
                return "".join(chr(c + 64) for c in (v, w, x, y, z))
    return "no solution"

def main():
    out = []
    for ln in sys.stdin.read().split("\n"):
        ln = ln.strip()
        if not ln:
            continue
        parts = ln.split()
        target = int(parts[0])
        letters = parts[1]
        out.append(solve_one(target, letters))
    sys.stdout.write("\n".join(out))

main()
