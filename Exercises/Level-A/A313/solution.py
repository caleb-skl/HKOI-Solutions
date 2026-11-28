import sys
sys.setrecursionlimit(10000)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, K = data[0], data[1]
    vals = data[2:]
    u = [[0] * (n + 1)]
    for i in range(1, n + 1):
        u.append([0] + vals[(i - 1) * n:i * n])
    # cost[l][r] = sum of u_{ij} over l <= i < j <= r (1-indexed people).
    # u is symmetric with a zero diagonal, so this is half the sum of u over
    # the square [l..r] x [l..r], taken from a 2D prefix sum in O(1).
    pref = [[0] * (n + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        row = 0
        ui = u[i]
        pi = pref[i]
        pim1 = pref[i - 1]
        for j in range(1, n + 1):
            row += ui[j]
            pi[j] = pim1[j] + row

    def square_sum(l, r):
        return (pref[r][r] - pref[l - 1][r] - pref[r][l - 1]
                + pref[l - 1][l - 1])

    cost = [[0] * (n + 1) for _ in range(n + 1)]
    for l in range(1, n + 1):
        cl = cost[l]
        for r in range(l, n + 1):
            cl[r] = square_sum(l, r) // 2
    INF = float("inf")
    # dp_prev[i] = min cost of partitioning the first i people into g-1 groups.
    dp_prev = [INF] * (n + 1)
    for i in range(1, n + 1):
        dp_prev[i] = cost[1][i]
    for g in range(2, K + 1):
        dp_cur = [INF] * (n + 1)

        def solve(l, r, opt_l, opt_r):
            if l > r:
                return
            mid = (l + r) // 2
            best = INF
            best_k = -1
            start = max(opt_l, g - 1)
            end = min(mid - 1, opt_r)
            cm = cost
            for j in range(start, end + 1):
                if dp_prev[j] == INF:
                    continue
                v = dp_prev[j] + cm[j + 1][mid]
                if v < best:
                    best = v
                    best_k = j
            dp_cur[mid] = best
            solve(l, mid - 1, opt_l, best_k if best_k != -1 else opt_r)
            solve(mid + 1, r, best_k if best_k != -1 else opt_l, opt_r)

        solve(g, n, g - 1, n - 1)
        dp_prev = dp_cur
    print(dp_prev[n] if K >= 1 else 0)

main()
