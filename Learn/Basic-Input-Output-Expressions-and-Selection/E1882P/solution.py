import math
N = int(input())
c = round(math.sqrt(N))
ok = any(k * k == N for k in (c - 1, c, c + 1) if k >= 0)
print("Square" if ok else "Not square")
