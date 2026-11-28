H, W = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(H)]
C = int(input())
print(sum(grid[r][C - 1] for r in range(H)))
