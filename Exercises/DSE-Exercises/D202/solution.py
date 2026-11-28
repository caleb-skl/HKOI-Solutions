import math
N = int(input())
small, large = [], []
for d in range(1, math.isqrt(N) + 1):
    if N % d == 0:
        small.append(d)
        if d * d != N:
            large.append(N // d)
for d in small + large[::-1]:
    print(d)
