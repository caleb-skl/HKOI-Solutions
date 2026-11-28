import sys
from fractions import Fraction
from math import gcd

def lcm(a, b):
    return a // gcd(a, b) * b

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    periods = data[1:]
    p1 = periods[0]
    num_lcm = 1
    den_gcd = 0
    for p in periods[1:]:
        if p == p1:
            continue
        # Planet p is on planet 1's line again exactly at multiples of
        # p1 * p / (2 * |p - p1|): the relative angle must be a multiple
        # of pi, i.e. 2t(1/p1 - 1/p) must be an integer.
        f = Fraction(p1 * p, 2 * abs(p - p1))
        num_lcm = lcm(num_lcm, f.numerator)
        den_gcd = gcd(den_gcd, f.denominator)
    t = Fraction(num_lcm, den_gcd)
    if t.denominator == 1:
        print(t.numerator)
    else:
        print(f"{t.numerator} / {t.denominator}")

main()
