H, W = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(H)]
R, C, V = map(int, input().split())
grid[R - 1][C - 1] = V
for row in grid:
    print(" ".join(str(x) for x in row))
