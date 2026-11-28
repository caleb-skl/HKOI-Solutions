import math
PI = 3.141592653589793
L, D = map(int, input().split())
H = L * math.sin(D * PI / 180)
print(f"{H:.3f}")
