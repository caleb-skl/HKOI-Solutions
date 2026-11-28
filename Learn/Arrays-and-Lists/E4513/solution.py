H, W = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(H)]
for row in range(H):
    print(" ".join(str(x) for x in grid[row]))
