import math
a = float(input())
b = float(input())
c = float(input())
d = b * b - 4 * a * c
if d < -1e-12:
    print("None")
elif abs(d) <= 1e-12:
    print(f"{-b / (2 * a):.3f}")
else:
    r1 = (-b - math.sqrt(d)) / (2 * a)
    r2 = (-b + math.sqrt(d)) / (2 * a)
    lo, hi = min(r1, r2), max(r1, r2)
    print(f"{lo:.3f} {hi:.3f}")
