import sys
from collections import deque

# Directions: 0 = north, 1 = east, 2 = south, 3 = west (clockwise order).
DR = [-1, 0, 1, 0]
DC = [0, 1, 0, -1]

def solve_one(n, grid):
    # grid rows are given north to south. Start = southwestern-most cell,
    # goal = northeastern-most cell.
    start = (n - 1, 0)
    goal = (0, n - 1)
    walls = frozenset(
        (r, c) for r in range(n) for c in range(n) if grid[r][c] == "O"
    )
    if start == goal:
        return 0
    if start in walls:
        return 0
    seen = {(start, 0, walls)}
    dq = deque([(start, 0, walls, 0)])
    while dq:
        (r, c), d, w, dist = dq.popleft()
        # Action 1: move one step in the compass direction.
        nr, nc = r + DR[d], c + DC[d]
        if 0 <= nr < n and 0 <= nc < n and (nr, nc) not in w:
            if (nr, nc) == goal:
                return dist + 1
            state = ((nr, nc), d, w)
            if state not in seen:
                seen.add(state)
                dq.append(((nr, nc), d, w, dist + 1))
        # Action 2: rotate the compass 90 degrees clockwise; all walls move
        # one step in the direction the compass then points. Walls that would
        # leave the board are gone; a rotation that would push a wall onto
        # the player's cell is not possible.
        d2 = (d + 1) % 4
        moved = set()
        ok = True
        for (wr, wc) in w:
            tr, tc = wr + DR[d2], wc + DC[d2]
            if (tr, tc) == (r, c):
                ok = False
                break
            if 0 <= tr < n and 0 <= tc < n:
                moved.add((tr, tc))
        if ok:
            w2 = frozenset(moved)
            state = ((r, c), d2, w2)
            if state not in seen:
                seen.add(state)
                dq.append(((r, c), d2, w2, dist + 1))
    return 0

def main():
    lines = [ln.rstrip("\n") for ln in sys.stdin]
    out = []
    i = 0
    while i < len(lines):
        ln = lines[i].strip()
        i += 1
        if not ln:
            continue
        n = int(ln)
        if n == 0:
            break
        grid = []
        while len(grid) < n and i < len(lines):
            row = lines[i].strip()
            i += 1
            if len(row) < n:
                continue
            grid.append(row[:n])
        out.append(str(solve_one(n, grid)))
    sys.stdout.write("\n".join(out))

main()
