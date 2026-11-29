# NOI 2014 "消除遊戲" (Elimination Game) -- output-only
# task; the judge's input files are external, so this
# is a heuristic player: it reads one board instance
# in the documented format from stdin and prints a
# legal sequence of operations. Repeatedly it searches
# (depth-first, with an expansion cap) for the
# highest-scoring path whose number is prime or a
# palindrome, plays it, applies gravity, and stops
# when no scoring path exists or K operations are
# used. Scores follow the statement: an operation
# scores l^c1 (if the number is prime, else 1) plus
# l^c2 (if it is a palindrome, else 1), and a total of
# 2 means 0, so only genuinely scoring paths are
# played.

import sys

sys.setrecursionlimit(1000000)

def is_prime(N):
    if N < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if N % p == 0:
            return N == p
    d = N - 1
    r = 0
    while d % 2 == 0:
        d //= 2
        r += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, N)
        if x in (1, N - 1):
            continue
        for _ in range(r - 1):
            x = x * x % N
            if x == N - 1:
                break
        else:
            return False
    return True

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n, m, K = next(it), next(it), next(it)
    lmin, lmax = next(it), next(it)
    c1, c2, F = next(it), next(it), next(it)
    grid = [[next(it) for _ in range(m)] for _ in range(n)]
    def op_score(digits):
        l = len(digits)
        N = 0
        for d in digits:
            N = N * 10 + d
        ps = l ** c1 if is_prime(N) else 1
        s = str(N)
        qs = l ** c2 if s == s[::-1] else 1
        if ps == 1 and qs == 1:
            return 0
        return ps + qs
    def gravity():
        for j in range(m):
            col = [grid[i][j] for i in range(n) if grid[i][j] != -1]
            for i in range(n):
                grid[i][j] = -1
            for k, v in enumerate(col):
                grid[n - len(col) + k][j] = v
    ops = []
    expansions = [0]
    def search_from(sx, sy, limit):
        best = [0, None]
        path = [(sx, sy)]
        digits = [grid[sx][sy]]
        seen = {(sx, sy)}
        def dfs(x, y):
            if expansions[0] > limit:
                return
            expansions[0] += 1
            l = len(path)
            if l >= lmin:
                sc = op_score(digits)
                if sc > best[0]:
                    best[0] = sc
                    best[1] = list(path)
            if l == lmax:
                return
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if 0 <= nx < n and 0 <= ny < m and (nx, ny) not in seen \
                        and grid[nx][ny] != -1:
                    seen.add((nx, ny))
                    path.append((nx, ny))
                    digits.append(grid[nx][ny])
                    dfs(nx, ny)
                    path.pop()
                    digits.pop()
                    seen.discard((nx, ny))
        dfs(sx, sy)
        return best
    while len(ops) < K:
        best = [0, None]
        expansions[0] = 0
        for i in range(n):
            for j in range(m):
                if grid[i][j] > 0:
                    sc, path = search_from(i, j, 300000)
                    if sc > best[0]:
                        best = [sc, path]
        if best[1] is None:
            break
        path = best[1]
        ops.append(path)
        for (x, y) in path:
            grid[x][y] = -1
        gravity()
    out = [str(len(ops))]
    for path in ops:
        parts = [str(len(path))]
        for (x, y) in path:
            parts.append(str(x + 1))
            parts.append(str(y + 1))
        out.append(" ".join(parts))
    sys.stdout.write("\n".join(out) + "\n")

solve()
