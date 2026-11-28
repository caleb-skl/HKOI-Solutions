N = int(input())
matrix = [[float(x) for x in input().split()] for _ in range(N)]
From, To = map(int, input().split())
r = min(From, To) - 1
c = max(From, To) - 1
print(f"{matrix[r][c]:.1f}")
