h, w = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(h)]
r1, r2 = map(int, input().split())
grid[r1], grid[r2] = grid[r2], grid[r1]
for row in grid:
    print(*row)
