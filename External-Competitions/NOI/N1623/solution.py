# NOI 2016 "曠野大計算" (The Great Wilderness
# Calculation); the N1623 page states it is identical
# to M23A1. The program reads the subtask number and
# prints a flea-computer program (one node per line)
# solving that subtask. Node semantics as documented
# on the page: I takes the next input; O i outputs
# node i; + and * are add and multiply; - i negates;
# > i j compares (1 if node i > node j, else 0);
# M i j is the maximum; E and L are exp and ln.
# Operands may be node numbers or constants. Only the
# sample-pinned subtask 1 is beyond doubt; the other
# constructions use the semantics above and avoid the
# shift nodes entirely (the page's symbol for
# right-shift collides with compare).
#
# Constructions: 1 = the page's sample program.
# 2: 1/(1+e^{17a}) as exp(-ln(1 + exp(17a))).
# 3: sign = [a>0] - [0>a].  4: |a| = max(a, -a).
# 5: Horner doubling over the 32 input bits.
# 6/7: bits extracted greedily from the top
# (bit_k = [rem > 2^k - 1]); 7 recombines xor bits.
# 8: a * 0.1.  9: Batcher sorting network on 16
# inputs with max/sum-minus-max comparators.
# 10: (a*b) mod m by binary expansion: terms
# (b*2^k) mod m by doubling with a conditional
# subtraction (x >= m iff not (m > x)), accumulated
# under the bits of a, all in exact integers.

import sys

class Builder:
    def __init__(self):
        self.lines = []
    def emit(self, text):
        self.lines.append(text)
        return len(self.lines)
    def inp(self):
        return self.emit("I")
    def out(self, a):
        return self.emit(f"O {a}")
    def add(self, a, b):
        return self.emit(f"+ {a} {b}")
    def mul(self, a, b):
        return self.emit(f"* {a} {b}")
    def neg(self, a):
        return self.emit(f"- {a}")
    def cmp(self, a, b):
        return self.emit(f"> {a} {b}")
    def mx(self, a, b):
        return self.emit(f"M {a} {b}")
    def exp(self, a):
        return self.emit(f"E {a}")
    def ln(self, a):
        return self.emit(f"L {a}")

def extract_bits(B, x):
    rem = x
    bits = []
    for k in range(31, -1, -1):
        c = B.cmp(rem, str((1 << k) - 1))
        bits.append(c)
        rem = B.add(rem, B.neg(B.mul(c, str(1 << k))))
    return bits  # most significant first

def build(t):
    B = Builder()
    if t == 1:
        for ln in ("I", "+ 1 1", "- 2", "I", "+ 4 4", "- 5",
                   "+ 3 6", "- 7", "- 8", "O 9"):
            B.emit(ln)
    elif t == 2:
        a = B.inp()
        e = B.exp(B.mul(a, "17"))
        inv = B.exp(B.neg(B.ln(B.add(e, "1"))))
        B.out(inv)
    elif t == 3:
        a = B.inp()
        B.out(B.add(B.cmp(a, "0"), B.neg(B.cmp("0", a))))
    elif t == 4:
        a = B.inp()
        B.out(B.mx(a, B.neg(a)))
    elif t == 5:
        bits = [B.inp() for _ in range(32)]
        v = bits[0]
        for b in bits[1:]:
            v = B.add(B.add(v, v), b)
        B.out(v)
    elif t == 6:
        a = B.inp()
        for c in extract_bits(B, a):
            B.out(c)
    elif t == 7:
        a = B.inp()
        b = B.inp()
        ba = extract_bits(B, a)
        bb = extract_bits(B, b)
        xb = []
        for x, y in zip(ba, bb):
            tt = B.mul(x, y)
            xb.append(B.add(B.add(x, y), B.neg(B.add(tt, tt))))
        v = xb[0]
        for bit in xb[1:]:
            v = B.add(B.add(v, v), bit)
        B.out(v)
    elif t == 8:
        a = B.inp()
        B.out(B.mul(a, "0.1"))
    elif t == 9:
        vals = [B.inp() for _ in range(16)]
        def comparator(i, j):
            x, y = vals[i], vals[j]
            hi = B.mx(x, y)
            lo = B.add(B.add(x, y), B.neg(hi))
            vals[i], vals[j] = lo, hi
        def merge(lo, n, r):
            step = 2 * r
            if step < n:
                merge(lo, n, step)
                merge(lo + r, n, step)
                for i in range(lo + r, lo + n - r, step):
                    comparator(i, i + r)
            else:
                comparator(lo, lo + r)
        def sort(lo, n):
            if n > 1:
                sort(lo, n // 2)
                sort(lo + n // 2, n // 2)
                merge(lo, n, 1)
        sort(0, 16)
        for v in vals:
            B.out(v)
    elif t == 10:
        a = B.inp()
        b = B.inp()
        m = B.inp()
        bits = extract_bits(B, a)  # MSB first
        bits_b = extract_bits(B, b)
        def reduce_mod(x):
            ge = B.add("1", B.neg(B.cmp(m, x)))  # 1 iff x >= m
            return B.add(x, B.neg(B.mul(ge, m)))
        # b mod m by Horner over the bits of b (one
        # conditional subtraction per step suffices,
        # since the running value stays below 2m)
        r = B.mul(bits[0], "0")
        for bit in bits_b:
            r = reduce_mod(B.add(B.add(r, r), bit))
        terms = [r]
        for _ in range(31):
            terms.append(reduce_mod(B.add(terms[-1], terms[-1])))
        acc = None
        for k in range(32):
            bit = bits[31 - k]  # weight 2^k
            term = B.mul(bit, terms[k])
            acc = term if acc is None else reduce_mod(B.add(acc, term))
        B.out(reduce_mod(acc))
    return B.lines

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    t = int(data[0])
    sys.stdout.write("\n".join(build(t)) + "\n")

solve()
