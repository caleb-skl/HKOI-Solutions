import sys
from itertools import product

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, k = data[0], data[1]
    a = data[2:2 + n]
    h = n // 2
    left, right = a[:h], a[h:]
    sums = {}
    for coeffs in product((-1, 0, 1), repeat=len(left)):
        s = sum(c * v for c, v in zip(coeffs, left))
        sums.setdefault(s, coeffs)
    for coeffs in product((-1, 0, 1), repeat=len(right)):
        s = sum(c * v for c, v in zip(coeffs, right))
        need = k - s
        if need in sums:
            c = list(sums[need]) + list(coeffs)
            print("Yes")
            print(" ".join(map(str, c)))
            return
    print("No")

main()
