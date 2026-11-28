H, W = map(int, input().split())
R, C, V = map(int, input().split())
grid = [[0] * W for _ in range(H)]
grid[R - 1][C - 1] = V
for row in range(H):
    for column in range(W):
        if column > 0:
            print(" ", end="")
        print(grid[row][column], end="")
    print()
