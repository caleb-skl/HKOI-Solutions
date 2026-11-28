h, w = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(h)]
border = []
for col in range(w):
    border.append(grid[0][col])
for row in range(1, h):
    border.append(grid[row][w - 1])
if h > 1:
    for col in range(w - 2, -1, -1):
        border.append(grid[h - 1][col])
if w > 1:
    for row in range(h - 2, 0, -1):
        border.append(grid[row][0])
print(*border)
