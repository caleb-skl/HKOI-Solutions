H, W = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(H)]
R = int(input())
print(sum(grid[R - 1]))
