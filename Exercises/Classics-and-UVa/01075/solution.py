import sys
from collections import deque

def main():
    raw = sys.stdin.read().split("\n")
    lines = [ln.rstrip("\r") for ln in raw]
    board = []
    idx = 0
    while idx < len(lines) and len(board) < 9:
        if lines[idx] != "":
            board.append(lines[idx])
        idx += 1
    rest = []
    while idx < len(lines):
        rest.extend(lines[idx].split())
        idx += 1
    nums = list(map(int, rest))
    pr, pc = nums[0] - 1, nums[1] - 1
    nboxes = nums[2]
    boxes = []
    for i in range(nboxes):
        boxes.append((nums[3 + 2 * i] - 1, nums[4 + 2 * i] - 1))
    walls = set()
    targets = set()
    for r in range(9):
        for c in range(9):
            ch = board[r][c]
            if ch == "#":
                walls.add((r, c))
            elif ch == "X":
                targets.add((r, c))
    start_boxes = frozenset(boxes)
    if targets <= start_boxes:
        print(0)
        return
    start = ((pr, pc), start_boxes)
    dist = {start: 0}
    dq = deque([start])
    DIRS = ((-1, 0), (1, 0), (0, -1), (0, 1))
    while dq:
        state0 = dq.popleft()
        (ppos, bx) = state0
        d = dist[state0]
        for dr, dc in DIRS:
            np_ = (ppos[0] + dr, ppos[1] + dc)
            if np_ in walls:
                continue
            if np_ in bx:
                bey = (np_[0] + dr, np_[1] + dc)
                if bey in walls or bey in bx:
                    continue
                nbx = frozenset((bx - {np_}) | {bey})
            else:
                nbx = bx
            state = (np_, nbx)
            if state not in dist:
                if targets <= nbx:
                    print(d + 1)
                    return
                dist[state] = d + 1
                dq.append(state)
    print(-1)

main()
