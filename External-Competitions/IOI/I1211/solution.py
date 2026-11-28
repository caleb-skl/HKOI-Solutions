# IOI 2012 "Pebbling Odometer" (HKOI version) -- output-only task.
# The answers are the Davinci programs in subtask1.txt,
# subtask2.txt and subtask3.txt (subtasks 4 and 5 are open-ended
# optimisation subtasks; see the README). This file is a
# simulator for the Davinci language (variant B of the page) plus
# a verifier that checks the three archived programs on every
# input their subtasks allow.
#
# Language: Davinci starts at (0,0) facing north on a 256x256
# grid; a move that would leave the grid has no effect (as the
# page's first example shows). Commands: left, right, move, get,
# put, halt; labels end with ':'; jumps: jump L (always),
# border L (if on the border), pebble L (if the current cell
# holds a pebble). '#' starts a comment.

import os

def parse(text):
    prog, labels = [], {}
    for raw in text.splitlines():
        line = raw.split("#", 1)[0].strip()
        if not line:
            continue
        if line.endswith(":"):
            labels[line[:-1]] = len(prog)
            continue
        parts = line.split()
        prog.append((parts[0], parts[1] if len(parts) > 1 else None))
    return prog, labels

def simulate(text, pebbles, max_steps=1000000):
    prog, labels = parse(text)
    grid = dict(pebbles)
    r, c, d = 0, 0, 0  # direction 0=N, 1=E, 2=S, 3=W
    dirs = [(-1, 0), (0, 1), (1, 0), (0, -1)]
    pc = steps = 0
    while 0 <= pc < len(prog) and steps < max_steps:
        cmd, arg = prog[pc]
        steps += 1
        if cmd == "halt":
            break
        elif cmd == "left":
            d = (d + 3) % 4; pc += 1
        elif cmd == "right":
            d = (d + 1) % 4; pc += 1
        elif cmd == "move":
            dr, dc = dirs[d]
            nr, nc = r + dr, c + dc
            if 0 <= nr <= 255 and 0 <= nc <= 255:
                r, c = nr, nc
            pc += 1
        elif cmd == "get":
            if grid.get((r, c), 0) > 0:
                grid[(r, c)] -= 1
            pc += 1
        elif cmd == "put":
            if grid.get((r, c), 0) < 15:
                grid[(r, c)] = grid.get((r, c), 0) + 1
            pc += 1
        elif cmd == "jump":
            pc = labels[arg]
        elif cmd == "pebble":
            pc = labels[arg] if grid.get((r, c), 0) > 0 else pc + 1
        elif cmd == "border":
            on = r in (0, 255) or c in (0, 255)
            pc = labels[arg] if on else pc + 1
        else:
            raise ValueError("bad command: " + cmd)
    return (r, c), grid, steps

def _load(name):
    here = os.path.dirname(os.path.abspath(__file__))
    with open(os.path.join(here, name)) as f:
        return f.read()

def verify():
    p1 = _load("subtask1.txt")
    for x in range(16):
        for y in range(16):
            pos, _, steps = simulate(p1, {(0, 0): x, (0, 1): y})
            assert pos == ((0, 0) if x <= y else (0, 1)), (x, y, pos)
            assert steps <= 1000
    print("subtask1.txt: all 256 cases pass")
    p2 = _load("subtask2.txt")
    for x in range(16):
        for y in range(16):
            _, grid, steps = simulate(p2, {(0, 0): x, (0, 1): y})
            assert grid.get((0, 0), 0) == x and grid.get((0, 1), 0) == y
            assert all(v == 0 for k, v in grid.items()
                       if k not in ((0, 0), (0, 1)))
            assert steps <= 2000
    print("subtask2.txt: all 256 cases pass")
    p3 = _load("subtask3.txt")
    for x in range(0, 61):
        for y in range(0, 61):
            if x == y or (x + y) % 2:
                continue
            pos, _, steps = simulate(p3, {(0, x): 1, (0, y): 1})
            assert pos == (0, (x + y) // 2), (x, y, pos)
            assert steps <= 200000
    print("subtask3.txt: all cases up to column 60 pass")

if __name__ == "__main__":
    verify()
