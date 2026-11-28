from decimal import Decimal
import math
x = Decimal(input().strip())
print(math.floor(x + Decimal("0.5")))
