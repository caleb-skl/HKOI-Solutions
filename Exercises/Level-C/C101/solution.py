import sys
from fractions import Fraction

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, cap = data[0], data[1]
    items = []
    idx = 2
    for _ in range(n):
        items.append((data[idx], data[idx + 1]))
        idx += 2
    items.sort(key=lambda x: Fraction(x[1], x[0]), reverse=True)
    total = Fraction(0)
    for w, v in items:
        if cap == 0:
            break
        take = min(w, cap)
        total += Fraction(take * v, w)
        cap -= take
    print(float(total))

main()
