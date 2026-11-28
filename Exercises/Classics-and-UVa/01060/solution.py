import sys
from decimal import Decimal, ROUND_DOWN, getcontext

getcontext().prec = 60

def main():
    data = sys.stdin.read().split()
    if len(data) < 3:
        return
    value = Decimal(data[0])
    R = Decimal(data[1])
    n = int(Decimal(data[2])) if "." in data[2] else int(data[2])
    cent = Decimal("0.01")
    for _ in range(n):
        dep = (value * R / 100).quantize(cent, rounding=ROUND_DOWN)
        if dep == 0:
            break
        value -= dep
    print(f"{value:.2f}")

main()
