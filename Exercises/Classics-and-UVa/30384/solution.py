import sys
from collections import deque

# Cells are (x, y) with x = 1..6 (west to east) and y = 1..4 (north to
# south; the first input line is y = 1). Wall segments: ("V", k, y) is the
# vertical segment west of column k + 1, i.e. between columns k and k + 1,
# for k = 0..6 (k = 0 and k = 6 are the boundary); ("H", x, k) is the
# horizontal segment north of row k + 1, between rows k and k + 1, for
# k = 0..4 (k = 0 and k = 4 are the boundary). Segments on the boundary
# can never be pushed; an inner segment can be pushed in the direction of
# movement when the segment directly behind it is free (the pushed wall
# may end up on a boundary segment, closing that exit).

def is_boundary(seg):
    kind, a, b = seg
    if kind == "V":
        return a == 0 or a == 6
    return b == 0 or b == 4

def seg_in_dir(x, y, d):
    # the segment of cell (x, y) in direction d
    if d == "W":
        return ("V", x - 1, y)
    if d == "E":
        return ("V", x, y)
    if d == "N":
        return ("H", x, y - 1)
    return ("H", x, y)  # S

DIRS = {"N": (0, -1), "S": (0, 1), "E": (1, 0), "W": (-1, 0)}

def solve_one(sx, sy, grid):
    walls = set()
    for y in range(1, 5):
        for x in range(1, 7):
            p = grid[y - 1][x - 1]
            if p & 1:
                walls.add(("V", x - 1, y))
            if p & 2:
                walls.add(("H", x, y - 1))
            if p & 4:
                walls.add(("V", x, y))
            if p & 8:
                walls.add(("H", x, y))
    start = (sx, sy, frozenset(walls))
    seen = {start}
    dq = deque([(sx, sy, frozenset(walls), 0)])
    while dq:
        x, y, w, dist = dq.popleft()
        for d, (dx, dy) in DIRS.items():
            seg = seg_in_dir(x, y, d)
            nx, ny = x + dx, y + dy
            if seg not in w:
                if not (1 <= nx <= 6 and 1 <= ny <= 4):
                    return dist + 1  # stepped out through an opening
                state = (nx, ny, w)
                if state not in seen:
                    seen.add(state)
                    dq.append((nx, ny, w, dist + 1))
            elif not is_boundary(seg):
                behind = seg_in_dir(nx, ny, d)
                if behind not in w:
                    w2 = frozenset((w - {seg}) | {behind})
                    state = (nx, ny, w2)
                    if state not in seen:
                        seen.add(state)
                        dq.append((nx, ny, w2, dist + 1))
    return -1

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i + 1 < len(data):
        sx, sy = data[i], data[i + 1]
        i += 2
        vals = data[i:i + 24]
        i += 24
        if len(vals) < 24:
            break
        grid = [vals[r * 6:(r + 1) * 6] for r in range(4)]
        out.append(str(solve_one(sx, sy, grid)))
    sys.stdout.write("\n".join(out))

main()
