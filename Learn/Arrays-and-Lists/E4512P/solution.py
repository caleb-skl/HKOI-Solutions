H, W = map(int, input().split())
grid = [[0] * W for _ in range(H)]
for row in range(H):
    values = list(map(int, input().split()))
    for column in range(W):
        grid[row][column] = values[column]
for row in range(H):
    print(" ".join(str(x) for x in grid[row]))
