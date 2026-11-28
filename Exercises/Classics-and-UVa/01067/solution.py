import sys
from collections import deque

# wall bits: left = 1, bottom = 2, right = 4, top = 8
def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip() != ""]
    if not lines:
        return
    n = int(lines[0])
    grid = []
    for ln in lines[1:1 + n]:
        grid.append([int(ch, 16) for ch in ln[:n]])
    # find the exit: a boundary opening other than the entrance
    # (entrance = left side of the top-left cell)
    exit_cell = None
    for r in range(n):
        for c in range(n):
            v = grid[r][c]
            if r == 0 and not (v & 8) and (r, c) != (0, 0):
                exit_cell = (r, c)
            if r == n - 1 and not (v & 2):
                exit_cell = (r, c)
            if c == 0 and not (v & 1) and (r, c) != (0, 0):
                exit_cell = (r, c)
            if c == n - 1 and not (v & 4):
                exit_cell = (r, c)
    # top-left cell's top side would also be an opening; treat (0,0) openings other than left as exit
    if exit_cell is None and not (grid[0][0] & 8):
        exit_cell = (0, 0)
    start = (0, 0)
    parent = {start: None}
    dq = deque([start])
    while dq:
        r, c = dq.popleft()
        if (r, c) == exit_cell:
            break
        v = grid[r][c]
        nbrs = []
        if not (v & 8) and r > 0 and not (grid[r - 1][c] & 2):
            nbrs.append((r - 1, c))
        if not (v & 2) and r < n - 1 and not (grid[r + 1][c] & 8):
            nbrs.append((r + 1, c))
        if not (v & 1) and c > 0 and not (grid[r][c - 1] & 4):
            nbrs.append((r, c - 1))
        if not (v & 4) and c < n - 1 and not (grid[r][c + 1] & 1):
            nbrs.append((r, c + 1))
        for nb in nbrs:
            if nb not in parent:
                parent[nb] = (r, c)
                dq.append(nb)
    path = set()
    cur = exit_cell
    while cur is not None:
        path.add(cur)
        cur = parent[cur]
    out = []
    for r in range(n):
        out.append("".join("*" if (r, c) in path else "." for c in range(n)))
    sys.stdout.write("\n".join(out))

main()
