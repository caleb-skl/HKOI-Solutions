A, B, C = map(int, input().split())
D = B * B - 4 * A * C
print(2 if D > 0 else 1 if D == 0 else 0)
