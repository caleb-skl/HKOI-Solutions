import sys
from fractions import Fraction

def verdict_determined(sides):
    # sides: list of 3 Fractions (all known)
    if max(sides) > 130 or sum(sides) > 220:
        return "Pay for consignment!"
    return "Carry it on board!"

def main():
    data = list(map(int, sys.stdin.read().split()))
    if len(data) < 4:
        return
    V, L, W, H = data[0], data[1], data[2], data[3]
    known = [x for x in (L, W, H) if x != -1]
    unknown = 3 - len(known)
    if any(x > 130 for x in known):
        print("Pay for consignment!")
        return
    if unknown == 0:
        print(verdict_determined([Fraction(L), Fraction(W), Fraction(H)]))
        return
    if unknown == 1:
        prod = 1
        for x in known:
            prod *= x
        missing = Fraction(V, prod)
        sides = [Fraction(x) for x in known] + [missing]
        print(verdict_determined(sides))
        return
    if unknown == 2:
        a = Fraction(known[0])
        P = Fraction(V, known[0])  # product of the two unknown sides
        # good assignment exists? need W in I, a + W + P/W <= 220, all sides <= 130 (a checked)
        lo = max(Fraction(10), P / 130)
        hi = min(Fraction(130), P / 10)
        good = False
        if lo <= hi:
            # minimise g(W) = W + P/W over [lo, hi]; unconstrained min at sqrt(P)
            if P >= lo * lo and P <= hi * hi:
                min_g = None  # use comparison: 2*sqrt(P) <= 220 - a  <=>  4P <= (220-a)^2
                good = (220 - a) >= 0 and 4 * P <= (220 - a) * (220 - a)
            elif P < lo * lo:
                good = a + lo + P / lo <= 220
            else:
                good = a + hi + P / hi <= 220
        if not good:
            print("Pay for consignment!")
            return
        # never consigned? max sum = a + 10 + P/10; max side of unknowns = P/10
        if P / 10 <= 130 and a + 10 + P / 10 <= 220:
            print("Carry it on board!")
            return
        print("Not sure!")
        return
    # unknown == 3: only V known
    if 27 * V > 220 ** 3:  # even the balanced cube has sum > 220
        print("Pay for consignment!")
        return
    if V <= 13000:  # largest possible side V/100 <= 130 and largest sum V/100 + 20 <= 220
        print("Carry it on board!")
        return
    print("Not sure!")

main()
