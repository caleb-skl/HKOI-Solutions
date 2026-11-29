import sys
from math import gcd

# M2532 Coprime Cycle (output-only task): solver program.
# Reads one test case (N K, then the array A) and prints an array A'
# with A_i <= A'_i <= 2*10^18 that is "elegant": any two entries at
# cyclic distance at most K are coprime. Greedy left-to-right: each
# entry is raised to the smallest value coprime to all already-fixed
# entries within distance K (only gcd tests are needed, no factoring);
# a repair pass then fixes wrap-around conflicts the same way. A bumped
# entry is chosen coprime to all its current neighbours, and entries
# bumped later avoid it in turn, so the repair terminates quickly.

LIMIT = 2 * 10**18

def neighbours(i, n, K):
    seen = set()
    for d in range(1, K + 1):
        seen.add((i + d) % n)
        seen.add((i - d) % n)
    seen.discard(i)
    return seen

def smallest_valid(x, i, A, n, K):
    nbrs = neighbours(i, n, K)
    while True:
        ok = True
        for j in nbrs:
            if gcd(x, A[j]) != 1:
                ok = False
                break
        if ok:
            return x
        x += 1
        if x > LIMIT:
            raise ValueError("exceeded 2*10^18")

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, K = data[0], data[1]
    A = data[2:2 + n]
    B = A[:]
    for i in range(n):
        # only earlier entries within linear distance K are final here
        x = B[i]
        while True:
            ok = True
            for d in range(1, K + 1):
                j = i - d
                if j < 0:
                    break
                if gcd(x, B[j]) != 1:
                    ok = False
                    break
            if ok:
                break
            x += 1
        B[i] = x
    # repair wrap-around conflicts
    for _ in range(n + 2):
        changed = False
        for i in range(n):
            nbrs = neighbours(i, n, K)
            if any(gcd(B[i], B[j]) != 1 for j in nbrs):
                B[i] = smallest_valid(B[i] + 1, i, B, n, K)
                changed = True
        if not changed:
            break
    sys.stdout.write(" ".join(map(str, B)) + "\n")

if __name__ == "__main__":
    solve()
