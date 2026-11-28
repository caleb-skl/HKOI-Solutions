import sys

def solve_one(m, n, grid):
    INF = float("inf")
    # dp[r][c]: min cost from column c to the end, starting at row r in column c
    dp = [[0] * n for _ in range(m)]
    for r in range(m):
        dp[r][n - 1] = grid[r][n - 1]
    for c in range(n - 2, -1, -1):
        for r in range(m):
            best = INF
            for dr in (-1, 0, 1):
                nr = (r + dr) % m
                if dp[nr][c + 1] < best:
                    best = dp[nr][c + 1]
            dp[r][c] = grid[r][c] + best
    total = min(dp[r][0] for r in range(m))
    # lexicographically smallest optimal path
    path = []
    cur = None
    for r in range(m):
        if dp[r][0] == total:
            cur = r
            break
    path.append(cur)
    for c in range(1, n):
        for nr in sorted({(cur - 1) % m, cur, (cur + 1) % m}):
            if grid[cur][c - 1] + dp[nr][c] == dp[cur][c - 1]:
                cur = nr
                break
        path.append(cur)
    return path, total

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        m = data[i]
        n = data[i + 1]
        i += 2
        vals = data[i:i + m * n]
        i += m * n
        grid = [vals[r * n:(r + 1) * n] for r in range(m)]
        path, total = solve_one(m, n, grid)
        out.append(" ".join(str(r + 1) for r in path))
        out.append(str(total))
    sys.stdout.write("\n".join(out))

main()
