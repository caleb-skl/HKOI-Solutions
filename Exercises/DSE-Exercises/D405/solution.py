R, C = map(int, input().split())
grid = [input().strip() for _ in range(R)]
north = sum(1 for c in range(C) if any(grid[r][c] == '#' for r in range(R)))
south = north
east = sum(1 for r in range(R) if '#' in grid[r])
west = east
print(north)
print(east)
print(south)
print(west)
