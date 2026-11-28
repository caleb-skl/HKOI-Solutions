import sys
from collections import deque

TARGET_ROWS = ["11111", "01111", "00 11", "00001", "00000"]
KNIGHT = [(-2, -1), (-2, 1), (-1, -2), (-1, 2), (1, -2), (1, 2), (2, -1), (2, 1)]

# Precompute knight neighbours for each of the 25 squares.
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
    return black, empty

def neighbours_of(state):
    black, empty = state
    for s in NEIGHBOURS[empty]:
        if (black >> s) & 1:
            nb = black - (1 << s) + (1 << empty)
        else:
            nb = black
        yield (nb, s), s

def main():
    raw = sys.stdin.read().split("\n")
    rows = []
    for i in range(5):
        line = raw[i] if i < len(raw) else ""
        rows.append(line.rstrip("\r").ljust(5)[:5])
    start = encode(rows)
    target = encode(TARGET_ROWS)
    if start == target:
        return
    # Meet in the middle: breadth-first search up to 10 moves from each
    # end (the minimum is guaranteed to be at most 20).
    # From the start: parent[state] = (previous state, from-square of the
    # knight that moved forward into the empty square).
    parent_f = {start: None}
    frontier = [start]
    dist_f = {start: 0}
    for depth in range(10):
        nxt = []
        for st in frontier:
            for ns, s in neighbours_of(st):
                if ns not in parent_f:
                    parent_f[ns] = (st, s)
                    dist_f[ns] = depth + 1
                    nxt.append(ns)
        frontier = nxt
    # From the target: parent_b[state] = (next state towards the target,
    # from-square of the knight that moves forward in that step, which is
    # the empty square of the next state).
    parent_b = {target: None}
    frontier = [target]
    dist_b = {target: 0}
    for depth in range(10):
        nxt = []
        for st in frontier:
            for ns, s in neighbours_of(st):
                if ns not in parent_b:
                    # Forward direction is ns -> st: the knight standing on
                    # st's empty square (in state ns) moves into ns's empty
                    # square, which is s.
                    parent_b[ns] = (st, st[1])
                    dist_b[ns] = depth + 1
                    nxt.append(ns)
        frontier = nxt
    best = None
    best_total = None
    for st, d1 in dist_f.items():
        if st in dist_b:
            tot = d1 + dist_b[st]
            if best_total is None or tot < best_total:
                best_total = tot
                best = st
    moves = []
    st = best
    while parent_f[st] is not None:
        prev, s = parent_f[st]
        moves.append(s)
        st = prev
    moves.reverse()
    st = best
    while parent_b[st] is not None:
        nxt_state, s = parent_b[st]
        moves.append(s)
        st = nxt_state
    out = [f"{s // 5 + 1} {s % 5 + 1}" for s in moves]
    sys.stdout.write("\n".join(out))

main()
