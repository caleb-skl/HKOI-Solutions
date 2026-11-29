import sys

CAP = 10 ** 19

def solve() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0]); K = int(data[1])
    rows = [data[2 + i].decode() for i in range(n)]
    A = [[rows[i][j] == '1' for j in range(n)] for i in range(n)]
    # Maximum possible number of paths (all allowed edges built), capped.
    ways = [0] * n
    ways[0] = 1
    for v in range(1, n):
        s = 0
        for u in range(v):
            if A[u][v]:
                s += ways[u]
                if s > CAP:
                    s = CAP
                    break
        ways[v] = s
    if K > ways[n - 1]:
        print("Impossible")
        return
    # Greedy growth: f[v] = number of paths from 1 to v in our construction.
    # Invariant: every value in [0, R] is a subset sum of {f[1..v]} so far,
    # where R = sum of f values so far. f[v] is chosen as a large subset sum
    # of the allowed predecessors' f values, at most R + 1.
    f = [0] * n
    f[0] = 1
    chosen = [[] for _ in range(n)]
    R = 1
    for v in range(1, n - 1):
        if R >= K:
            break
        preds = [u for u in range(v) if A[u][v] and f[u] > 0]
        if not preds:
            continue
        preds.sort(key=lambda u: f[u])
        # absorb small predecessors: their subset sums cover [0, rho]
        rho = 0
        absorbed = []
        big = []
        for u in preds:
            if f[u] <= rho + 1:
                rho += f[u]
                absorbed.append(u)
            else:
                big.append(u)
        # subset sums of the big predecessors, capped at R + 1, with
        # backpointers: sums[s] = (u, prev_sum)
        sums = {0: None}
        overflow = False
        for u in big:
            add = {}
            for s in list(sums.keys()):
                ns = s + f[u]
                if ns <= R + 1 and ns not in sums and ns not in add:
                    add[ns] = (u, s)
            sums.update(add)
            if len(sums) > 400000:
                overflow = True
                break
        def big_subset(target):
            out = []
            s = target
            while s:
                u, prev = sums[s]
                out.append(u)
                s = prev
            return out
        def absorbed_subset(target):
            # absorbed values form a coverage-complete sequence: greedy works
            out = []
            rem = target
            for u in reversed(absorbed):
                if f[u] <= rem:
                    rem -= f[u]
                    out.append(u)
            assert rem == 0
            return out
        best_val = rho
        best_preds = list(absorbed)
        if not overflow:
            for s in sums:
                if s == 0:
                    continue
                if s <= R + 1 - rho:
                    val = rho + s
                    if val > best_val:
                        best_val = val
                        best_preds = list(absorbed) + big_subset(s)
                elif s <= R + 1:
                    # top up with part of the absorbed coverage
                    val = R + 1
                    if val > best_val:
                        best_val = val
                        best_preds = absorbed_subset(R + 1 - s) + big_subset(s)
        if best_val > 0:
            f[v] = best_val
            chosen[v] = best_preds
            R += best_val
    if R < K:
        # The greedy growth stalled below K (should not happen on the
        # contest data; K <= max paths was checked above).
        print("Impossible")
        return
    # Final subset of {f[0..n-2]} summing to K (descending greedy, valid
    # because the f sequence is coverage-complete).
    rem = K
    into_capital = []
    for v in range(n - 2, -1, -1):
        if f[v] > 0 and f[v] <= rem:
            rem -= f[v]
            into_capital.append(v)
    assert rem == 0
    C = [[0] * n for _ in range(n)]
    for v in into_capital:
        C[v][n - 1] = C[n - 1][v] = 1
    for v in range(1, n - 1):
        for u in chosen[v]:
            C[u][v] = C[v][u] = 1
    print("Possible")
    for i in range(n):
        print("".join('1' if C[i][j] else '0' for j in range(n)))

if __name__ == "__main__":
    solve()
