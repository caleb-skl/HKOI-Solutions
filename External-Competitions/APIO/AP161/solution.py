# APIO 2016 "Boat".
# Each school i sends nothing, or x_i boats with
# a_i <= x_i <= b_i; the sent values must be
# strictly increasing in i. Count non-empty choices
# mod 1e9+7. Coordinate-compress the values at all
# a_i and b_i + 1: inside an elementary segment of
# length L the set of schools covering it is
# constant. Let G[i] be the number of valid
# assignments of the first i schools using values
# below the current segment. For a segment, a chain
# of r active schools sending inside it can pick
# its r increasing values in C(L, r) ways; chain
# weights are accumulated school by school.

import sys

MOD = 1000000007

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    N = next(it)
    A = []
    B = []
    pts = set()
    for _ in range(N):
        a, b = next(it), next(it)
        A.append(a)
        B.append(b)
        pts.add(a)
        pts.add(b + 1)
    pts = sorted(pts)
    G = [1] * (N + 1)  # G[i]: assignments of first i schools
    for k in range(len(pts) - 1):
        lo, hi = pts[k], pts[k + 1]
        L = hi - lo
        active = [i for i in range(N) if A[i] <= lo and B[i] >= hi - 1]
        if not active:
            continue
        rmax = min(len(active), L)
        # binom C(L, r) for r = 0..rmax, mod MOD
        C = [1] * (rmax + 1)
        for r in range(1, rmax + 1):
            C[r] = C[r - 1] * (L - r + 1) % MOD * pow(r, MOD - 2, MOD) % MOD
        H = G[:]
        add = [0] * (N + 1)  # A_s at index s (1-based school)
        pref = [0] * (rmax + 2)  # pref[r]: sum of P[r] over processed active schools
        for i in active:
            s = i + 1
            P = [0] * (rmax + 2)
            P[1] = H[s - 1]
            for r in range(2, rmax + 1):
                P[r] = pref[r - 1]
            tot = 0
            for r in range(1, rmax + 1):
                if P[r] and r <= L:
                    tot = (tot + P[r] * C[r]) % MOD
            add[s] = tot
            for r in range(1, rmax + 1):
                pref[r] = (pref[r] + P[r]) % MOD
        run_add = 0
        for i in range(1, N + 1):
            run_add = (run_add + add[i]) % MOD
            G[i] = (H[i] + run_add) % MOD
    print((G[N] - 1) % MOD)

solve()
