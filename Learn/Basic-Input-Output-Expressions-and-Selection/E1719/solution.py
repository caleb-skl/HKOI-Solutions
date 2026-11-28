from decimal import Decimal, ROUND_HALF_UP
x = Decimal(input().strip())
print(x.quantize(Decimal("0.1"), rounding=ROUND_HALF_UP))
