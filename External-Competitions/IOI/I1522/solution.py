import sys

# IOI 2015 "Sorting" (HKOI version). In each round the system first
# applies its given swap (X_i, Y_i); then you apply one swap of your
# choice (any two positions, possibly equal). Output the smallest R
# and your R swaps so that the array is sorted after your swap in
# round R-1. It is guaranteed that sorting within M rounds is
# possible.
#
# Method (the classical plates-and-apples argument): view the
# system's swaps as acting on positions and your swaps as acting on
# values (swapping two values wherever they currently are). The two
# kinds of operation commute, so after t rounds the combined effect
# is the same as if the system first made all t of its swaps and you
# then made all t of yours. Let B_t be the initial array after the
# system's first t swaps. You can finish in t rounds iff B_t can be
# sorted by at most t swaps of values, i.e. iff N - cycles(B_t) <= t
# (a value swap raises the cycle count by at most one). Feasibility
# is monotone in t, so binary search finds the smallest feasible t;
# the value swaps that sort B_t are then translated back into
# position swaps round by round.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it)
    S = [next(it) for _ in range(n)]
    m = next(it)
    xs = []
    ys = []
    for _ in range(m):
        xs.append(next(it)); ys.append(next(it))

    def cycles_after(t):
        B = list(S)
        for i in range(t):
            x, y = xs[i], ys[i]
            B[x], B[y] = B[y], B[x]
        seen = [False] * n
        c = 0
        for i in range(n):
            if not seen[i]:
                c += 1
                j = i
                while not seen[j]:
                    seen[j] = True
                    j = B[j]
        return c, B

    lo, hi = 0, m  # hi is feasible (guaranteed), lo-1 is not
    while lo < hi:
        mid = (lo + hi) // 2
        c, _ = cycles_after(mid)
        if n - c <= mid:
            hi = mid
        else:
            lo = mid + 1
    t = lo
    if t == 0:
        print(0)
        return
    _, B = cycles_after(t)
    # value swaps sorting B: repeatedly swap the value at position i
    # with value i itself (positions i and pos[i] exchange contents)
    C = list(B)
    pos = [0] * n
    for i, v in enumerate(C):
        pos[v] = i
    moves = []  # pairs of values
    for i in range(n):
        if C[i] != i:
            u = C[i]
            v = i
            pu, pv = pos[u], pos[v]
            C[pu], C[pv] = C[pv], C[pu]
            pos[u], pos[v] = pv, pu
            moves.append((u, v))
    # translate to the real interleaved process
    A = list(S)
    where = [0] * n
    for i, v in enumerate(A):
        where[v] = i
    out = [str(t)]
    for i in range(t):
        x, y = xs[i], ys[i]
        A[x], A[y] = A[y], A[x]
        where[A[x]] = x
        where[A[y]] = y
        if i < len(moves):
            u, v = moves[i]
            p, q = where[u], where[v]
        else:
            p, q = 0, 0
        out.append(f"{p} {q}")
        A[p], A[q] = A[q], A[p]
        where[A[p]] = p
        where[A[q]] = q
    sys.stdout.write("\n".join(out))

solve()
