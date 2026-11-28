import sys

LIMIT = 2_000_000_000

def build():
    # Golomb's self-describing sequence via its run structure:
    # value v occurs f(v) times. First compute f up to a few million with
    # the recurrence f(n) = 1 + f(n - f(f(n-1))), then build the run table
    # (start index of each value) until the runs cover LIMIT.
    f = [0, 1, 2]
    n = 3
    while len(f) <= 3_000_000:
        f.append(1 + f[n - f[f[n - 1]]])
        n += 1
    starts = []  # starts[v] = first index n with f(n) = v
    pos = 1
    v = 1
    while pos <= LIMIT:
        starts.append(pos)
        pos += f[v]
        v += 1
    return starts

STARTS = build()

def golomb(n):
    # binary search: largest v with STARTS[v - 1] <= n
    lo, hi = 1, len(STARTS)
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if STARTS[mid - 1] <= n:
            lo = mid
        else:
            hi = mid - 1
    return lo

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    for n in data:
        if n == 0:
            break
        out.append(str(golomb(n)))
    sys.stdout.write("\n".join(out))

main()
