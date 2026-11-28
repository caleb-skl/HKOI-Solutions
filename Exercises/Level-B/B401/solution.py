import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    t = data[0]
    cases = []
    max_n = 0
    idx = 1
    for _ in range(t):
        n, k = data[idx], data[idx + 1]
        idx += 2
        cases.append((n, k))
        if n > max_n:
            max_n = n
    MOD = 10 ** 9 + 7
    fact = [1] * (max_n + 1)
    for i in range(1, max_n + 1):
        fact[i] = fact[i - 1] * i % MOD
    invfact = [1] * (max_n + 1)
    invfact[max_n] = pow(fact[max_n], MOD - 2, MOD)
    for i in range(max_n, 0, -1):
        invfact[i - 1] = invfact[i] * i % MOD
    out = []
    for n, k in cases:
        out.append(str(fact[n] * invfact[k] % MOD * invfact[n - k] % MOD))
    sys.stdout.write("\n".join(out))

main()
