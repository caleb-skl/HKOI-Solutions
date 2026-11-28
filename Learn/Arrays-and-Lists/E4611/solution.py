h, w = map(int, input().split())
grid = [list(map(int, input().split())) for _ in range(h)]
for row in grid:
    print(*row[::-1])
