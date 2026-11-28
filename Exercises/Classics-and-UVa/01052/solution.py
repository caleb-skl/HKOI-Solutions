import sys

def main():
    data = sys.stdin.read().split()
    if len(data) < 2:
        return
    N = int(data[0])
    K = int(data[1])
    s_str = data[2] if len(data) > 2 else "1" * N
    S = 0
    for i, ch in enumerate(s_str[:N]):
        if ch == "1":
            S |= 1 << i
    if K == 0:
        print(s_str[:N])
        return
    # sieve of Eratosthenes up to N
    is_p = bytearray(b"\x01") * (N + 1)
    if N >= 0:
        is_p[0] = 0
    if N >= 1:
        is_p[1] = 0
    for i in range(2, int(N ** 0.5) + 1):
        if is_p[i]:
            step = i
            start = i * i
            is_p[start:N + 1:step] = b"\x00" * ((N - start) // step + 1)
    primes = [d for d in range(2, N + 1) if is_p[d]]
    full = (1 << N) - 1

    def step_state(S):
        # prefix parities of S by parallel XOR doubling
        P = S
        sh = 1
        while sh < N:
            P ^= (P << sh) & full
            sh <<= 1
        total = (P >> (N - 1)) & 1 if N >= 1 else 0
        R = P ^ (full if total else 0)  # bit x = parity of s[y] for y > x
        pp = 0
        for p in primes:
            pp ^= (S << p) & full
            pp ^= S >> p
        A = R ^ pp ^ (S >> 1)
        return S ^ A

    seen = {S: 0}
    t = 0
    while t < K:
        S = step_state(S)
        t += 1
        if t == K:
            break
        if S in seen:
            t0 = seen[S]
            period = t - t0
            if period > 0:
                rem = (K - t) % period
                for _ in range(rem):
                    S = step_state(S)
                t = K
                break
            seen[S] = t
        else:
            seen[S] = t
    out = "".join("1" if (S >> i) & 1 else "0" for i in range(N))
    print(out)

main()
