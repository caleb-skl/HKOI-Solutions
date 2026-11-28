H, W = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(H)]
R, C = map(int, input().split())
print(grid[R - 1][C - 1])
