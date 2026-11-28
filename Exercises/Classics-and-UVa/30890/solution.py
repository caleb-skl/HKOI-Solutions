import sys
from heapq import heappush, heappop

def solve_one(N, M, S, treasures):
    tset = {}
    for idx, (x, y) in enumerate(treasures):
        tset.setdefault((x, y), []).append(idx)
    T = len(treasures)
    # state: (row, col, frozenset/bitmask of collected treasures)
    # cost = steps; entering the start cell may already collect a treasure.
    start_mask = 0
    for idx in tset.get((0, 0), []):
        start_mask |= 1 << idx
    from math import inf
    dist = {(0, 0, start_mask): 0}
    pq = [(0, 0, 0, start_mask)]
    goal = (N - 1, M - 1)
    while pq:
        d, r, c, mask = heappop(pq)
        if dist.get((r, c, mask)) != d:
            continue
        if (r, c) == goal and bin(mask).count("1") >= S:
            return d
        for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nr, nc = r + dr, c + dc
            if 0 <= nr < N and 0 <= nc < M:
                nmask = mask
                for idx in tset.get((nr, nc), []):
                    nmask |= 1 << idx
                if dist.get((nr, nc, nmask), inf) > d + 1:
                    dist[(nr, nc, nmask)] = d + 1
                    heappush(pq, (d + 1, nr, nc, nmask))
    return -1

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    out = []
    i = 0
    while i < len(lines):
        parts = list(map(int, lines[i].split()))
        i += 1
        if len(parts) < 3:
            continue
        N, M, S = parts[0], parts[1], parts[2]
        treasures = []
        while i < len(lines):
            p2 = list(map(int, lines[i].split()))
            if len(p2) >= 3:
                break
            if len(p2) == 2:
                treasures.append((p2[0], p2[1]))
                i += 1
            else:
                break
        out.append(str(solve_one(N, M, S, treasures)))
    sys.stdout.write("\n".join(out))

main()
