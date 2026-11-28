import sys
lines = [ln.strip() for ln in sys.stdin.read().splitlines() if ln.strip()]
boards = []nif lines and lines[0].isdigit():
    T = int(lines[0])
    rows = lines[1:]
    for t in range(T):
        boards.append(rows[t * 3:(t + 1) * 3])
else:
    for i in range(0, len(lines) - 2, 3):
        boards.append(lines[i:i + 3])
for b in boards:
    def wins(p):
        lines8 = [b[0], b[1], b[2], b[0][0] + b[1][0] + b[2][0], b[0][1] + b[1][1] + b[2][1], b[0][2] + b[1][2] + b[2][2], b[0][0] + b[1][1] + b[2][2], b[0][2] + b[1][1] + b[2][0]]
        return p * 3 in lines8
    if wins('X'):
        print("X wins")
    elif wins('O'):
        print("O wins")
    elif all('.' not in row for row in b):
        print("Draw")
    else:
        print("Not ended")
