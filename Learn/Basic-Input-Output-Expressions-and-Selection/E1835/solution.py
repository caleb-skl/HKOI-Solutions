import math
A, B, D = map(int, input().split())
X = (-B + math.sqrt(D)) / (2 * A)
print(f"{X:.3f}")
