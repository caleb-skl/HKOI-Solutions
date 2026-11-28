import sys
import math
import random

def distinct_prime_factors(m):
    if m == 1:
        return []
    factors = set()
    x = m
    # Trial division up to 10^6 (sieved primes).
    limit = 10 ** 6
    sieve = bytearray([1]) * (limit + 1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(limit ** 0.5) + 1):
        if sieve[i]:
            sieve[i * i::i] = b"\x00" * len(sieve[i * i::i])
    for p in range(2, limit + 1):
        if not sieve[p]:
            continue
        if x % p == 0:
            factors.add(p)
            while x % p == 0:
                x //= p
        if x == 1:
            return sorted(factors)
    if x == 1:
        return sorted(factors)

    def is_prime(n):
        if n < 2:
            return False
        for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
            if n % p == 0:
                return n == p
        d = n - 1
        r = 0
        while d % 2 == 0:
            d //= 2
            r += 1
        # Deterministic Miller-Rabin bases for n < 2^64.
        for a in (2, 325, 9375, 28178, 450775, 9780504, 1795265022):
            if a % n == 0:
                continue
            v = pow(a, d, n)
            if v in (1, n - 1):
                continue
            for _ in range(r - 1):
                v = v * v % n
                if v == n - 1:
                    break
            else:
                return False
        return True

    def pollard(n):
        if n % 2 == 0:
            return 2
        if n % 3 == 0:
            return 3
        while True:
            c = random.randrange(1, n)
            f = lambda v: (v * v + c) % n
            t = f(random.randrange(n))
            h = f(f(t))
            while True:
                d = math.gcd(abs(t - h), n)
                if d == n:
                    break
                if d != 1:
                    return d
                t = f(t)
                h = f(f(h))

    stack = [x]
    while stack:
        v = stack.pop()
        if v == 1:
            continue
        if is_prime(v):
            factors.add(v)
            continue
        d = pollard(v)
        stack.append(d)
        stack.append(v // d)
    return sorted(factors)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    primes = distinct_prime_factors(m)
    r = len(primes)
    total = 0
    for mask in range(1 << r):
        prod = 1
        bits = 0
        for i in range(r):
            if mask >> i & 1:
                bits += 1
                prod *= primes[i]
                if prod > n:
                    break
        term = n // prod if prod <= n else 0
        total += term if bits % 2 == 0 else -term
    print(total)

main()
