import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, a, b, c = data[0], data[1], data[2], data[3]
    MOD = 10 ** 9 + 7
    if n <= 3:
        print(1)
        return
    f1 = f2 = f3 = 1  # F_{i-3}, F_{i-2}, F_{i-1} rolling window
    for _ in range(4, n + 1):
        f1, f2, f3 = f2, f3, (a * f3 + b * f2 + c * f1) % MOD
    print(f3)

main()
