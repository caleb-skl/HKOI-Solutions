from decimal import Decimal, ROUND_CEILING
F = Decimal(input().strip())
half = (F / 2).quantize(Decimal("0.1"), rounding=ROUND_CEILING)
print(f"{half:.1f}")
