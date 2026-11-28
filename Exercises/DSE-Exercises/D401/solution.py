import sys
N = int(input())
if N >= 2:
    sieve = bytearray(b"\x01") * (N + 1)
    sieve[0] = sieve[1] = 0
    import math
    for p in range(2, math.isqrt(N) + 1):
        if sieve[p]:
            step = p
            start = p * p
            sieve[start:N + 1:step] = b"\x00" * ((N - start) // step + 1)
    sys.stdout.write("\n".join(str(i) for i in range(2, N + 1) if sieve[i]))
