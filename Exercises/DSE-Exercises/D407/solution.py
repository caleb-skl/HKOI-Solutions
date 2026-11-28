import sys
tokens = sys.stdin.read().split()
if tokens:
    it = iter(tokens)
    R, C, N = int(next(it)), int(next(it)), int(next(it))
    board = [['X'] * C for _ in range(R)]
    out = []
    for i in range(1, N + 1):
        try:
            r1, c1, r2, c2 = (int(next(it)) for _ in range(4))
        except StopIteration:
            break
        valid = (0 <= r1 < R and 0 <= c1 < C and 0 <= r2 < R and 0 <= c2 < C
                 and board[r1][c1] == 'X' and board[r2][c2] == '.')
        jumped = None
        if valid:
            dr, dc = r2 - r1, c2 - c1
            if max(abs(dr), abs(dc)) == 1:
                pass
            elif abs(dr) in (0, 2) and abs(dc) in (0, 2) and (dr != 0 or dc != 0):
                mr, mc = r1 + dr // 2, c1 + dc // 2
                if board[mr][mc] == 'X':
                    jumped = (mr, mc)
                else:
                    valid = False
            else:
                valid = False
        out.append(f"Move #{i}:")
        if not valid:
            out.append("Invalid move")
        else:
            board[r1][c1] = '.'
            board[r2][c2] = 'X'
            if jumped:
                board[jumped[0]][jumped[1]] = '.'
            out.extend("".join(row) for row in board)
    sys.stdout.write("\n".join(out))
