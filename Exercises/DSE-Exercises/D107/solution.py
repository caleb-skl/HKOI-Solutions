import math
N = int(input())
r = math.isqrt(N)
is_square = r * r == N
m = 8 * N + 1
s = math.isqrt(m)
is_triangular = s * s == m
if is_square and is_triangular:
    print("Both")
elif is_square:
    print("Square")
elif is_triangular:
    print("Triangular")
else:
    print("Neither")
