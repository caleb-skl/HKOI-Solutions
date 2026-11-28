import sys

def roman_counts(n):
    # counts of I, V, X, L, C in the standard Roman numeral for n (1..99)
    table = [(90, "XC"), (50, "L"), (40, "XL"), (10, "X"), (9, "IX"),
             (5, "V"), (4, "IV"), (1, "I")]
    s = ""
    for val, sym in table:
        while n >= val:
            s += sym
            n -= val
    return (s.count("I"), s.count("V"), s.count("X"), s.count("L"), s.count("C"))

def main():
    prefix = [(0, 0, 0, 0, 0)]
    for n in range(1, 100):
        c = roman_counts(n)
        prev = prefix[-1]
        prefix.append(tuple(prev[i] + c[i] for i in range(5)))
    out = []
    for tok in sys.stdin.buffer.read().split():
        n = int(tok)
        if n == 0:
            break
        i, v, x, l, c = prefix[n]
        out.append(f"Problem {n}")
        out.append(f"{i} i, {v} v, {x} x, {l} l, {c} c")
    sys.stdout.write("\n".join(out))

main()
