import sys
from collections import deque

TARGET_ROWS = ["11111", "01111", "00 11", "00001", "00000"]
KNIGHT = [(-2, -1), (-2, 1), (-1, -2), (-1, 2), (1, -2), (1, 2), (2, -1), (2, 1)]
NEIGHBOURS = []
for r in range(5):
    for c in range(5):
        ns = []
        for dr, dc in KNIGHT:
            rr, cc = r + dr, c + dc
            if 0 <= rr < 5 and 0 <= cc < 5:
                ns.append(rr * 5 + cc)
        NEIGHBOURS.append(ns)

def encode(rows):
    black = 0
    empty = -1
    for r in range(5):
        for c in range(5):
            ch = rows[r][c]
            if ch == "1":
                black |= 1 << (r * 5 + c)
            elif ch == " ":
                empty = r * 5 + c
    return (black, empty)

def expand(dist, frontier):
    nxt = []
    for black, empty in frontier:
        for s in NEIGHBOURS[empty]:
            if (black >> s) & 1:
                nb = black - (1 << s) + (1 << empty)
            else:
                nb = black
            state = (nb, s)
            if state not in dist:
                dist[state] = dist[(black, empty)] + 1
                nxt.append(state)
    return nxt

def solve(rows):
    start = encode(rows)
    target = encode(TARGET_ROWS)
    if start == target:
        return 0
    # Bidirectional BFS; the page guarantees the answer is at most 10.
    dist_f = {start: 0}
    dist_b = {target: 0}
    front_f = [start]
    front_b = [target]
    for _ in range(5):
        front_f = expand(dist_f, front_f)
        common = [st for st in front_f if st in dist_b]
        if common:
            return min(dist_f[st] + dist_b[st] for st in common)
        front_b = expand(dist_b, front_b)
        common = [st for st in front_b if st in dist_f]
        if common:
            return min(dist_f[st] + dist_b[st] for st in common)
    # Fallback: plain BFS up to depth 10.
    dist = {start: 0}
    dq = deque([start])
    while dq:
        st = dq.popleft()
        if dist[st] >= 10:
            continue
        black, empty = st
        for s in NEIGHBOURS[empty]:
            if (black >> s) & 1:
                nb = black - (1 << s) + (1 << empty)
            else:
                nb = black
            ns = (nb, s)
            if ns not in dist:
                if ns == target:
                    return dist[st] + 1
                dist[ns] = dist[st] + 1
                dq.append(ns)
    return dist.get(target, -1)

def main():
    raw = sys.stdin.read().split("\n")
    rows = []
    for i in range(5):
        line = raw[i] if i < len(raw) else ""
        rows.append(line.rstrip("\r").ljust(5)[:5])
    print(solve(rows))

main()
