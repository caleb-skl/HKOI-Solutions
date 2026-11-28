import sys

def kth(a, la, na, b, lb, nb, m):
    # The m-th smallest (1-indexed) among a[la:la+na] and b[lb:lb+nb], both sorted.
    lo, hi = max(0, m - nb), min(m, na)
    while lo <= hi:
        i = (lo + hi) // 2  # take i elements from a
        j = m - i           # and j elements from b
        a_left = a[la + i - 1] if i > 0 else -10**18
        b_left = b[lb + j - 1] if j > 0 else -10**18
        a_right = a[la + i] if i < na else 10**18
        b_right = b[lb + j] if j < nb else 10**18
        if a_left <= b_right and b_left <= a_right:
            return max(a_left, b_left)
        if a_left > b_right:
            hi = i - 1
        else:
            lo = i + 1
    raise AssertionError("unreachable")

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = data[2:2 + n]
    b = data[2 + n:2 + 2 * n]
    idx = 2 + 2 * n
    out = []
    for _ in range(q):
        la, ra, lb, rb = data[idx], data[idx + 1], data[idx + 2], data[idx + 3]
        idx += 4
        na, nb = ra - la + 1, rb - lb + 1
        m = (na + nb + 1) // 2  # ceil(k/2)
        out.append(str(kth(a, la - 1, na, b, lb - 1, nb, m)))
    sys.stdout.write("\n".join(out))

main()
