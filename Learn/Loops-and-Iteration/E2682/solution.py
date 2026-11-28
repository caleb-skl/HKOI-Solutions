import math
N = int(input())
for a in range(1, math.isqrt(N) + 1):
    if N % a == 0:
        print(a, N // a)
