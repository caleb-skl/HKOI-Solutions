h, w = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(h)]
row, col = map(int, input().split())
total = 0
if row - 1 >= 0:
    total += grid[row - 1][col]
if row + 1 < h:
    total += grid[row + 1][col]
if col - 1 >= 0:
    total += grid[row][col - 1]
if col + 1 < w:
    total += grid[row][col + 1]
print(total)
