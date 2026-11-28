from decimal import Decimal
N = int(input())
prices = {}
for _ in range(N):
    code, price = input().split()
    prices[code] = Decimal(price)
M = int(input())
total = Decimal(0)
for _ in range(M):
    total += prices[input().strip()]
print(f"{total:.1f}")
