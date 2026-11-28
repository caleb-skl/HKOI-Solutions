import sys
from collections import deque

GOAL = (1, 2, 3, 4, 5, 0)
NEI = {0: (1, 3), 1: (0, 2, 4), 2: (1, 5), 3: (0, 4), 4: (1, 3, 5), 5: (2, 4)}

def parse_board(lines):
    cells = []
    for line in lines:
        toks = [t.strip() for t in line.split("  ")]
        while len(toks) < 3:
            toks.append("")
        for t in toks[:3]:
            cells.append(int(t) if t else 0)
    return tuple(cells)

def fmt_board(state):
    out = []
    for r in range(2):
        cells = []
        for c in range(3):
            v = state[r * 3 + c]
            cells.append(str(v) if v else " ")
        out.append("  ".join(cells).rstrip())
    return out

def main():
    raw = sys.stdin.read().split("\n")
    lines = [ln for ln in raw if ln.strip() != "" or ln == ""]
    # take the first two non-empty-ish lines that contain digits or spaces
    board_lines = []
    for ln in raw:
        if len(board_lines) < 2 and (any(ch.isdigit() for ch in ln) or ln.strip(" ") == ""):
            if any(ch.isdigit() for ch in ln):
                board_lines.append(ln)
    if len(board_lines) < 2:
        return
    start = parse_board(board_lines[:2])
    parent = {start: None}
    dq = deque([start])
    while dq:
        st = dq.popleft()
        if st == GOAL:
            break
        z = st.index(0)
        for nb in NEI[z]:
            lst = list(st)
            lst[z], lst[nb] = lst[nb], lst[z]
            ns = tuple(lst)
            if ns not in parent:
                parent[ns] = st
                dq.append(ns)
    path = []
    st = GOAL
    while st is not None:
        path.append(st)
        st = parent[st]
    path.reverse()
    blocks = ["\n".join(fmt_board(st)) for st in path]
    sys.stdout.write("\n\n".join(blocks))

main()
