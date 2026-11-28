import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    cases = []
    for i in range(0, len(data) - 2, 3):
        a, b, s = data[i], data[i + 1], data[i + 2]
        if a == 0 and b == 0 and s == 0:
            break
        cases.append((a, b, s))
    if not cases:
        return
    maxb = max(b for _, b, _ in cases)
    is_p = bytearray(b"\x01") * (maxb + 1)
    is_p[0] = 0
    if maxb >= 1:
        is_p[1] = 0
    for i in range(2, int(maxb ** 0.5) + 1):
        if is_p[i]:
            is_p[i * i:maxb + 1:i] = b"\x00" * ((maxb - i * i) // i + 1)
    primes = [i for i in range(2, maxb + 1) if is_p[i]]
    out = []
    for a, b, s in cases:
        found = [str(p) for p in primes if a <= p <= b and sum(map(int, str(p))) == s]
        if found:
            out.extend(found)
        else:
            out.append("None!")
        out.append("Finish!")
    sys.stdout.write("\n".join(out))

main()
