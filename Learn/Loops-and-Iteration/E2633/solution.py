N = int(input())
M = int(input())
primes = list(map(int, input().split()))
for p in primes:
    while N % p == 0:
        print(p)
        N //= p
    if N == 1:
        break
if N > 1:
    print(N)
