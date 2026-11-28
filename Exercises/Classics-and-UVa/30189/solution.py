import sys

def main():
    lines = sys.stdin.read().split("\n")
    out_blocks = []
    i = 0
    field = 0
    while i < len(lines):
        ln = lines[i].strip()
        i += 1
        if not ln:
            continue
        parts = ln.split()
        if len(parts) < 2:
            continue
        n, m = int(parts[0]), int(parts[1])
        if n == 0 and m == 0:
            break
        grid = []
        while len(grid) < n and i < len(lines):
            row = lines[i].rstrip()
            i += 1
            if len(row) < m:
                continue
            grid.append(row[:m])
        field += 1
        rows = [f"Field #{field}:"]
        for r in range(n):
            chars = []
            for c in range(m):
                if grid[r][c] == "*":
                    chars.append("*")
                else:
                    cnt = 0
                    for dr in (-1, 0, 1):
                        for dc in (-1, 0, 1):
                            if dr == 0 and dc == 0:
                                continue
                            rr, cc = r + dr, c + dc
                            if 0 <= rr < n and 0 <= cc < m and grid[rr][cc] == "*":
                                cnt += 1
                    chars.append(str(cnt))
            rows.append("".join(chars))
        out_blocks.append("\n".join(rows))
    sys.stdout.write("\n\n".join(out_blocks))

main()
