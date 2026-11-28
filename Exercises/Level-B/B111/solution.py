import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = [0] + data[2:2 + n]
    bit = [0] * (n + 2)

    def bit_add(i, delta):
        while i <= n:
            bit[i] += delta
            i += i & -i

    def bit_sum(i):
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & -i
        return s

    for i in range(1, n + 1):
        bit_add(i, a[i])
    idx = 2 + n
    out = []
    for _ in range(q):
        t = data[idx]
        if t == 1:
            l, r = data[idx + 1], data[idx + 2]
            out.append(str(bit_sum(r) - bit_sum(l - 1)))
        else:
            i, x = data[idx + 1], data[idx + 2]
            bit_add(i, x - a[i])
            a[i] = x
        idx += 3
    sys.stdout.write("\n".join(out))

main()
