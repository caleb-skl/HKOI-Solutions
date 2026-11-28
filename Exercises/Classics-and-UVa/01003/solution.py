import sys
sys.setrecursionlimit(1 << 25)

SEQ = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    k = data[0]
    hr, hc = data[1] - 1, data[2] - 1
    size = 1 << k
    board = [[-1] * size for _ in range(size)]
    board[hr][hc] = -2  # the hole
    next_id = [0]

    def tile(n, top, left, hole_r, hole_c):
        if n == 2:
            pid = next_id[0]
            next_id[0] += 1
            for dr in range(2):
                for dc in range(2):
                    if (top + dr, left + dc) != (hole_r, hole_c):
                        board[top + dr][left + dc] = pid
            return
        half = n // 2
        # The four centre cells, one per quadrant.
        centre = [(top + half - 1, left + half - 1), (top + half - 1, left + half),
                  (top + half, left + half - 1), (top + half, left + half)]
        # Which quadrant holds the hole?
        q = (1 if hole_r >= top + half else 0) * 2 + (1 if hole_c >= left + half else 0)
        pid = next_id[0]
        next_id[0] += 1
        new_holes = []
        for qi, (cr, cc) in enumerate(centre):
            if qi == q:
                new_holes.append((hole_r, hole_c))
            else:
                board[cr][cc] = pid
                new_holes.append((cr, cc))
        for qi in range(4):
            t2 = top + (half if qi >= 2 else 0)
            l2 = left + (half if qi % 2 == 1 else 0)
            tile(half, t2, l2, new_holes[qi][0], new_holes[qi][1])

    tile(size, 0, 0, hr, hc)
    npieces = next_id[0]
    cells = [[] for _ in range(npieces)]
    for r in range(size):
        for c in range(size):
            if board[r][c] >= 0:
                cells[board[r][c]].append((r, c))
    neighbours = [set() for _ in range(npieces)]
    for pid in range(npieces):
        for r, c in cells[pid]:
            for dr in (-1, 0, 1):
                for dc in (-1, 0, 1):
                    rr, cc = r + dr, c + dc
                    if 0 <= rr < size and 0 <= cc < size:
                        other = board[rr][cc]
                        if other >= 0 and other != pid:
                            neighbours[pid].add(other)
    label = [None] * npieces
    for pid in range(npieces):
        used = {label[q] for q in neighbours[pid] if label[q] is not None}
        i = 0
        while SEQ[i % len(SEQ)] in used:
            i += 1
        label[pid] = SEQ[i % len(SEQ)]
    out = []
    for r in range(size):
        out.append("".join("*" if board[r][c] == -2 else label[board[r][c]] for c in range(size)))
    sys.stdout.write("\n".join(out))

main()
