grid = [input().strip() for _ in range(3)]
lines = []
for r in range(3):
    lines.append([grid[r][0], grid[r][1], grid[r][2]])
for c in range(3):
    lines.append([grid[0][c], grid[1][c], grid[2][c]])
lines.append([grid[0][0], grid[1][1], grid[2][2]])
lines.append([grid[0][2], grid[1][1], grid[2][0]])
winner = None
for player in ("X", "O"):
    if any(all(cell == player for cell in line) for line in lines):
        winner = player
        break
print(f"{winner} wins" if winner else "No winner")
