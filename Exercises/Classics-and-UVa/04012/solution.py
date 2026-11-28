import sys

def main():
    try:
        sys.set_int_max_str_digits(1000000)
    except Exception:
        pass
    data = sys.stdin.read().split()
    if not data:
        return
    x = int(data[0])
    if x <= 0:
        print(0)
        return
    bits = bin(x)[2:]
    if "11" in bits:
        print(0)
        return
    L = len(bits)
    fib = [0] * (L + 3)
    fib[1] = 1
    fib[2] = 1
    for i in range(3, L + 3):
        fib[i] = fib[i - 1] + fib[i - 2]
    # numbers in S with bit length < L: sum of fib[l] for l = 1..L-1
    total = sum(fib[1:L])
    # numbers in S with bit length exactly L and <= x: x itself plus branches
    ans_same = 1
    prev = 1
    for i in range(1, L):
        bit = 1 if bits[i] == "1" else 0
        if bit == 1 and prev == 0:
            r = L - 1 - i
            ans_same += fib[r + 2]  # g(r) = fib(r+2): free suffix with no consecutive 1s
        prev = bit
    print(total + ans_same)

main()
