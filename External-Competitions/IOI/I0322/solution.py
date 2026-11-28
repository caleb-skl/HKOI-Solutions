# IOI 2003 "Amazing Robots".
# Both robots receive the same command each minute and move
# simultaneously with the guards. A guard patrols a straight
# segment of L squares (2..4), stepping one square per
# minute and reversing at the ends, so its period is
# 2(L-1) in {2, 4, 6}; the joint guard configuration repeats
# every lcm(2, 4, 6) = 12 minutes. Breadth-first search over
# (robot 1 cell or EXITED, robot 2 cell or EXITED, t mod 12)
# therefore finds a shortest safe command sequence. A move
# is unsafe for a robot if it ends the minute on a guard's
# new square, or swaps squares with a guard during the
# minute; a robot that has exited is safe.

import sys
from collections import deque

DIRS = {"N": (-1, 0), "S": (1, 0), "E": (0, 1), "W": (0, -1)}

class Maze:
    def __init__(self, grid, guards):
        self.R = len(grid)
        self.C = len(grid[0])
        self.grid = grid
        self.start = None
        for r in range(self.R):
            for c in range(self.C):
                if grid[r][c] == "X":
                    self.start = (r, c)
        self.guards = guards  # list of (r, c, length, (dr, dc))
        # guard positions for t mod 12
        self.gpos = []
        for t in range(12):
            ps = []
            for (r, c, L, (dr, dc)) in guards:
                per = 2 * (L - 1)
                o = t % per
                if o > L - 1:
                    o = per - o
                ps.append((r + dr * o, c + dc * o))
            self.gpos.append(ps)
    def step(self, pos, cmd, t):
        # pos: (r, c) or None (exited). Returns (newpos, captured)
        if pos is None:
            return None, False
        dr, dc = DIRS[cmd]
        r, c = pos
        nr, nc = r + dr, c + dc
        if not (0 <= nr < self.R and 0 <= nc < self.C):
            npos = None  # exits the maze
        elif self.grid[nr][nc] == "#":
            npos = pos
        else:
            npos = (nr, nc)
        if npos is not None:
            gold = self.gpos[t % 12]
            gnew = self.gpos[(t + 1) % 12]
            for i in range(len(self.guards)):
                if npos == gnew[i]:
                    return npos, True
                if npos == gold[i] and pos == gnew[i]:
                    return npos, True
        return npos, False

def solve():
    lines = sys.stdin.read().splitlines()
    idx = 0
    def next_line():
        nonlocal idx
        while idx < len(lines) and lines[idx] == "":
            idx += 1
        ln = lines[idx]
        idx += 1
        return ln
    mazes = []
    for _ in range(2):
        head = next_line().split()
        R, C = int(head[0]), int(head[1])
        grid = []
        for _ in range(R):
            grid.append(next_line().rstrip("\n"))
        G = int(next_line().split()[0])
        guards = []
        for _ in range(G):
            parts = next_line().split()
            r, c, L = int(parts[0]) - 1, int(parts[1]) - 1, int(parts[2])
            guards.append((r, c, L, DIRS[parts[3]]))
        mazes.append(Maze(grid, guards))
    m1, m2 = mazes
    start = (m1.start, m2.start, 0)
    parent = {start: None}
    dq = deque([start])
    goal = None
    while dq:
        p1, p2, ph = dq.popleft()
        t = parent[(p1, p2, ph)][1] if parent[(p1, p2, ph)] else 0
        if p1 is None and p2 is None:
            goal = (p1, p2, ph)
            break
        for cmd in "NSEW":
            n1, cap1 = m1.step(p1, cmd, t)
            if cap1:
                continue
            n2, cap2 = m2.step(p2, cmd, t)
            if cap2:
                continue
            state = (n1, n2, (t + 1) % 12)
            if state not in parent:
                parent[state] = ((p1, p2, ph), t + 1, cmd)
                dq.append(state)
    if goal is None:
        print(-1)
        return
    cmds = []
    s = goal
    while parent[s] is not None:
        prev, _, cmd = parent[s]
        cmds.append(cmd)
        s = prev
    cmds.reverse()
    out = [str(len(cmds))] + cmds
    sys.stdout.write("\n".join(out) + "\n")

solve()
