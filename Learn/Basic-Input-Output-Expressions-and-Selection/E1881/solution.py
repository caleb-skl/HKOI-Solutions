import math
N = int(input())
r = round(math.sqrt(N))
print("Square" if r * r == N else "Not square")
