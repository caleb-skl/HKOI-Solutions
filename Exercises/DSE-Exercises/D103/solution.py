import math
a = float(input())
b = float(input())
C = float(input())
area = 0.5 * a * b * math.sin(math.radians(C))
print(f"{area:.3f}")
