# IOI 2005 "Divisor Game" (grader task).
# play(N, isDivisibleBy) must determine Alice's K in [1, N]
# using as few "is K divisible by M?" questions as possible.
# Let d(N) be the optimal worst-case number of questions.
# Lower bound: d(N) >= pi(N) -- against the all-"no" answer
# sequence every prime p <= N must be asked outright (a prime
# candidate p is eliminated only by asking M = p itself), so
# any correct strategy needs at least pi(N) questions in the
# worst case. The strategy below matches pi(N): it asks the
# primes in increasing order, resolving each prime's exact
# exponent immediately after a "yes" (doubling probes plus
# binary search on the exponent), and stops as soon as the
# candidate set is a singleton. Its worst case equals pi(N)
# for every N <= 200 (verified exhaustively against every K)
# and on the adversarial families (K = 1, primes, prime
# powers, primorials) up to N = 10^5: the extra questions a
# prime power costs are always paid for by the primes that
# no longer need asking once the determined part of K makes
# the candidate set collapse.

def _primes_upto(N):
    sieve = bytearray([1]) * (N + 1)
    sieve[0] = 0
    if N >= 1:
        sieve[1] = 0
    for i in range(2, int(N ** 0.5) + 1):
        if sieve[i]:
            sieve[i * i::i] = bytearray(len(sieve[i * i::i]))
    return [i for i in range(2, N + 1) if sieve[i]]

def play(N, isDivisibleBy):
    if N == 1:
        return 1
    C = set(range(1, N + 1))
    def ask(M):
        nonlocal C
        ans = isDivisibleBy(M)
        if ans:
            C = {k for k in C if k % M == 0}
        else:
            C = {k for k in C if k % M != 0}
        return ans
    for p in _primes_upto(N):
        if len(C) == 1:
            break
        if not ask(p):
            continue
        if len(C) == 1:
            break
        # resolve the exponent of p in K; v >= 1 known
        maxe = 1
        pp = p
        while pp * p <= N:
            pp *= p
            maxe += 1
        lo = 1  # p^lo divides K
        e = 2
        hi = maxe + 1  # p^hi does not divide K (or hi = maxe+1 sentinel)
        while e <= maxe:
            if ask(p ** e):
                lo = e
                e *= 2
            else:
                hi = e
                break
        else:
            hi = maxe + 1
        while hi - lo > 1 and len(C) > 1:
            mid = (lo + hi) // 2
            if ask(p ** mid):
                lo = mid
            else:
                hi = mid
    return next(iter(C))
