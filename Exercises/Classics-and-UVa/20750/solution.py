import sys

def solutions_for(gr, gc):
    # rows[c] = row of the queen in column c (0-based); queen fixed at (gr, gc)
    res = []
    rows = [-1] * 8
    used_row = [False] * 8
    diag1 = [False] * 15  # r + c
    diag2 = [False] * 15  # r - c + 7
    def place(c):
        if c == 8:
            res.append(" ".join(str(r + 1) for r in rows))
            return
        candidates = [gr] if c == gc else range(8)
        for r in candidates:
            if used_row[r] or diag1[r + c] or diag2[r - c + 7]:
                continue
            rows[c] = r
            used_row[r] = diag1[r + c] = diag2[r - c + 7] = True
            place(c + 1)
            used_row[r] = diag1[r + c] = diag2[r - c + 7] = False
            rows[c] = -1
    place(0)
    return res

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    for i in range(0, len(data) - 1, 2):
        r, c = data[i] - 1, data[i + 1] - 1
        out.extend(solutions_for(r, c))
    sys.stdout.write("\n".join(out))

main()
