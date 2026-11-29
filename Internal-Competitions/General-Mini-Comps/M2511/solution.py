import sys

def solve() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it)); m = int(next(it))
    r1 = int(next(it)) - 1; c1 = int(next(it)) - 1
    r2 = int(next(it)) - 1; c2 = int(next(it)) - 1
    k = int(next(it))
    grid = [['.'] * m for _ in range(n)]

    def direction(a, b):
        drr = (b[0] - a[0]) % n
        dcc = (b[1] - a[1]) % m
        if drr == 1:
            return 'D'
        if drr == n - 1:
            return 'U'
        if dcc == 1:
            return 'R'
        return 'L'

    def emit(path):
        # path: list of cells; consecutive cells are torus-adjacent.
        # The flag's pad points back to the previous cell, forming a
        # 2-cycle through the flag, so after first reaching the flag at
        # step len(path) - 1 the walk reaches it again every 2 steps.
        for i in range(len(path) - 1):
            grid[path[i][0]][path[i][1]] = direction(path[i], path[i + 1])
        if len(path) >= 2:
            grid[path[-1][0]][path[-1][1]] = direction(path[-1], path[-2])
        print("Yes")
        for row in grid:
            print("".join(row))

    if r1 == r2 and c1 == c2:
        # start == flag
        if k % 2 == 0:
            nb = (r2, (c2 + 1) % m)
            grid[r2][c2] = 'R'
            grid[nb[0]][nb[1]] = 'L'
            print("Yes")
            for row in grid:
                print("".join(row))
            return
        # odd K: the flag cell must lie on an odd cycle whose length
        # divides K. Row scheme (M odd): row cycle plus detours of total
        # depth e gives every odd length M + 2e up to M + 2*floor(M/2)*(N-1);
        # column scheme (N odd) is symmetric.
        schemes = []
        if m % 2 == 1:
            schemes.append(('row', m, (m // 2) * (n - 1)))
        if n % 2 == 1:
            schemes.append(('col', n, (n // 2) * (m - 1)))
        if not schemes:
            print("No")
            return
        def achievable(ell):
            for kind, base, emax in schemes:
                if ell >= base and (ell - base) % 2 == 0 and (ell - base) // 2 <= emax:
                    return kind
            return None
        cands = set()
        d = 1
        kk = k
        # trial-divide up to 10^6 to find divisor candidates
        import math
        lim = min(kk, 10 ** 6)
        dd = 1
        while dd * dd <= kk and dd <= lim:
            if kk % dd == 0:
                cands.add(dd); cands.add(kk // dd)
            dd += 1 if dd == 1 else 2
        cands.add(k)
        chosen = None
        for ell in sorted(cands):
            if ell % 2 == 1 and k % ell == 0:
                kind = achievable(ell)
                if kind:
                    chosen = (ell, kind)
                    break
        if chosen is None:
            print("No")
            return
        ell, kind = chosen
        # build the cycle as an ordered list of cells starting at the flag
        cyc = []
        if kind == 'row':
            base = m
            e = (ell - base) // 2
            # detour depths on disjoint adjacent column pairs (edges
            # 1, 3, 5, ... of the row cycle), each at most n - 1
            depths = {}
            edge = 1
            while e > 0 and edge < m:
                dep = min(n - 1, e)
                depths[edge] = dep
                e -= dep
                edge += 2
            assert e == 0
            for j in range(m):
                cell = (r2, (c2 + j) % m)
                cyc.append(cell)
                if j in depths:
                    dep = depths[j]
                    col_a = (c2 + j) % m
                    col_b = (c2 + j + 1) % m
                    for t in range(1, dep + 1):
                        cyc.append(((r2 + t) % n, col_a))
                    for t in range(dep, 0, -1):
                        cyc.append(((r2 + t) % n, col_b))
            # cycle order: after the last cell we return to cyc[0]
        else:
            base = n
            e = (ell - base) // 2
            depths = {}
            edge = 1
            while e > 0 and edge < n:
                dep = min(m - 1, e)
                depths[edge] = dep
                e -= dep
                edge += 2
            assert e == 0
            for j in range(n):
                cell = ((r2 + j) % n, c2)
                cyc.append(cell)
                if j in depths:
                    dep = depths[j]
                    row_a = (r2 + j) % n
                    row_b = (r2 + j + 1) % n
                    for t in range(1, dep + 1):
                        cyc.append((row_a, (c2 + t) % m))
                    for t in range(dep, 0, -1):
                        cyc.append((row_b, (c2 + t) % m))
        assert len(cyc) == ell and len(set(cyc)) == ell and cyc[0] == (r2, c2)
        for i in range(ell):
            grid[cyc[i][0]][cyc[i][1]] = direction(cyc[i], cyc[(i + 1) % ell])
        print("Yes")
        for row in grid:
            print("".join(row))
        return

    dr = abs(r1 - r2)
    dc = abs(c1 - c2)
    vopts = [dr, n - dr] if dr > 0 else [0, n]
    hopts = [dc, m - dc] if dc > 0 else [0, m]
    best = None
    for dv in vopts:
        for dh in hopts:
            if dv == n and dh == 0:
                continue
            if dh == m and dv == 0:
                continue
            d = dv + dh
            if d <= k and (k - d) % 2 == 0:
                if best is None or d < best[0]:
                    best = (d, dv, dh)
    if best is None:
        print("No")
        return
    d, dv, dh = best
    step_v = 1 if (r2 - r1) % n == dv else -1
    step_h = 1 if (c2 - c1) % m == dh else -1
    if dv == n:
        step_v = 1
        moves = [('V', n - 1), ('H', dh), ('V', 1)]
    elif dh == m:
        step_h = 1
        moves = [('H', m - 1), ('V', dv), ('H', 1)]
    else:
        moves = [('V', dv), ('H', dh)]
    path = [(r1, c1)]
    r, c = r1, c1
    for axis, cnt in moves:
        for _ in range(cnt):
            if axis == 'V':
                r = (r + step_v) % n
            else:
                c = (c + step_h) % m
            path.append((r, c))
    assert path[-1] == (r2, c2) and len(path) == d + 1 and len(set(path)) == d + 1
    emit(path)

if __name__ == "__main__":
    solve()
