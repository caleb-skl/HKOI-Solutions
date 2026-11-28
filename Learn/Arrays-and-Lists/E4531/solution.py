N = int(input())
grid = [list(map(int, input().split())) for _ in range(N)]
letter = input().strip()
if letter == "O":
    print(*[grid[i][N - 1 - i] for i in range(N)])
else:
    print(*[grid[i][i] for i in range(N)])
