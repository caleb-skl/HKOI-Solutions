# IOI 2010 "Maze" (HKOI version) -- output-only task.
# Given a field of '#' (standing corn) and 'X' (obstacles),
# crush a set of '#' squares into '.' squares forming a tree
# with exactly one '.' square (the entrance) on the perimeter;
# the core -- the '.' square farthest from the entrance -- must
# be interior. The score grows with the entrance-to-core path
# length P, so the generator below grows a single long path:
# starting from a perimeter cell, it repeatedly extends the
# path head to a neighbouring cell that touches no other path
# cell (so the crushed squares always induce a simple path,
# hence a tree), preferring moves with the fewest onward
# options (Warnsdorff's heuristic), with randomised restarts
# keeping the longest result.
#
# make_maze(field) takes and returns a list of strings.
# Running this file directly converts field<n>.txt files named
# on the command line (or in the current directory) to
# maze<n>.txt files.

import random
import sys

def _neighbours(r, c, H, W):
    for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
        nr, nc = r + dr, c + dc
        if 0 <= nr < H and 0 <= nc < W:
            yield nr, nc

def _grow(field, H, W, start, rng):
    path = [start]
    in_path = {start}
    while True:
        hr, hc = path[-1]
        cands = []
        for nr, nc in _neighbours(hr, hc, H, W):
            if field[nr][nc] == "X" or (nr, nc) in in_path:
                continue
            if nr in (0, H - 1) or nc in (0, W - 1):
                continue  # only the entrance may be on the perimeter
            # the new cell may touch the path only at the head
            if any((ar, ac) in in_path
                   for ar, ac in _neighbours(nr, nc, H, W)
                   if (ar, ac) != (hr, hc)):
                continue
            cands.append((nr, nc))
        if not cands:
            break
        def onward(cell):
            cnt = 0
            for ar, ac in _neighbours(cell[0], cell[1], H, W):
                if field[ar][ac] == "X" or (ar, ac) in in_path:
                    continue
                if ar in (0, H - 1) or ac in (0, W - 1):
                    continue
                cnt += 1
            return cnt
        cands.sort(key=lambda cell: (onward(cell), rng.random()))
        nxt = cands[0]
        path.append(nxt)
        in_path.add(nxt)
    return path

def make_maze(field, attempts=40, seed=12345):
    H = len(field)
    W = len(field[0]) if H else 0
    entrances = [(r, c) for r in range(H) for c in range(W)
                 if field[r][c] != "X"
                 and (r in (0, H - 1) or c in (0, W - 1))]
    rng = random.Random(seed)
    best = []
    tries = 0
    for start in entrances:
        for _ in range(max(1, attempts // max(1, len(entrances)))):
            tries += 1
            p = _grow(field, H, W, start, rng)
            if len(p) > len(best):
                best = p
        if tries >= attempts:
            break
    grid = [list(row) for row in field]
    for r, c in best:
        grid[r][c] = "."
    return ["".join(row) for row in grid]

def path_length(maze):
    """Entrance-to-core distance P of a finished maze."""
    H = len(maze)
    W = len(maze[0]) if H else 0
    dots = [(r, c) for r in range(H) for c in range(W)
            if maze[r][c] == "."]
    if not dots:
        return 0
    start = next((r, c) for r, c in dots
                 if r in (0, H - 1) or c in (0, W - 1))
    dist = {start: 0}
    queue = [start]
    for u in queue:
        for v in _neighbours(u[0], u[1], H, W):
            if maze[v[0]][v[1]] == "." and v not in dist:
                dist[v] = dist[u] + 1
                queue.append(v)
    return max(dist.values())

def main(argv):
    names = argv[1:]
    if not names:
        import glob
        names = sorted(glob.glob("field*.txt"))
    for name in names:
        with open(name) as f:
            field = [line.rstrip("\n") for line in f if line.strip()]
        maze = make_maze(field)
        out = name.replace("field", "maze", 1)
        with open(out, "w") as f:
            f.write("\n".join(maze) + "\n")
        print(f"{name} -> {out}: P = {path_length(maze)}")

if __name__ == "__main__":
    main(sys.argv)
