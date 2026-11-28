import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    grid = [data[i * 9:(i + 1) * 9] for i in range(9)]
    rows = [set() for _ in range(9)]
    cols = [set() for _ in range(9)]
    boxes = [set() for _ in range(9)]
    empties = []
    for i in range(9):
        for j in range(9):
            v = grid[i][j]
            if v == 0:
                empties.append((i, j))
            else:
                rows[i].add(v); cols[j].add(v); boxes[(i // 3) * 3 + j // 3].add(v)

    def solve():
        if not empties:
            return True
        # Pick the empty cell with the fewest candidates (MRV).
        best_idx, best_cands = -1, None
        for idx, (i, j) in enumerate(empties):
            used = rows[i] | cols[j] | boxes[(i // 3) * 3 + j // 3]
            cands = [d for d in range(1, 10) if d not in used]
            if best_cands is None or len(cands) < len(best_cands):
                best_idx, best_cands = idx, cands
                if len(cands) <= 1:
                    break
        if not best_cands:
            return False
        i, j = empties.pop(best_idx)
        b = (i // 3) * 3 + j // 3
        for d in best_cands:
            grid[i][j] = d
            rows[i].add(d); cols[j].add(d); boxes[b].add(d)
            if solve():
                return True
            rows[i].remove(d); cols[j].remove(d); boxes[b].remove(d)
            grid[i][j] = 0
        empties.insert(best_idx, (i, j))
        return False

    solve()
    print("\n".join(" ".join(map(str, row)) for row in grid))

main()
