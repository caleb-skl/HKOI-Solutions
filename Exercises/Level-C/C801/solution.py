import sys

def main():
    lines = sys.stdin.read().split("\n")
    lines = [ln.rstrip("\r") for ln in lines]
    lines = [ln for ln in lines if ln != "" or True]
    if not lines:
        return
    first = lines[0].split()
    n, m = int(first[0]), int(first[1])
    grid = [list(lines[1 + i].strip()) for i in range(n)]
    xy = lines[1 + n].split()
    x, y = int(xy[0]) - 1, int(xy[1]) - 1
    stack = [(x, y)]
    grid[x][y] = "O"
    while stack:
        i, j = stack.pop()
        for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ni, nj = i + di, j + dj
            if 0 <= ni < n and 0 <= nj < m and grid[ni][nj] == ".":
                grid[ni][nj] = "O"
                stack.append((ni, nj))
    sys.stdout.write("\n".join("".join(row) for row in grid))

main()
