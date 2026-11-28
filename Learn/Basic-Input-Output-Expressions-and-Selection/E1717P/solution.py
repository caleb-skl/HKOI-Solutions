from decimal import Decimal
import math
x = Decimal(input().strip())
r1 = math.floor(x + Decimal("0.5"))
r2 = math.floor(abs(x) + Decimal("0.5"))
if x < 0:
    r2 = -r2
print(r1)
print(r2)
