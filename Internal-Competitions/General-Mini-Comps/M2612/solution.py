import sys
import bisect
from collections import defaultdict

INF = float("inf")


def fast_answer(N, M, starts, queries):
    """starts: list of (x, y) for players 1..N+M. Returns list of answers."""
    P = N + M
    px = [0] * (P + 1)
    py = [0] * (P + 1)
    for i in range(1, P + 1):
        px[i], py[i] = starts[i - 1]
    # same-row caps (right-movers) and same-column caps (up-movers): time-0 blockers
    rows = defaultdict(list)
    for i in range(1, N + 1):
        rows[py[i]].append(i)
    capR = {}
    for y, ids in rows.items():
        ids.sort(key=lambda i: px[i])
        for k, i in enumerate(ids):
            capR[i] = px[ids[k + 1]] - 1 if k + 1 < len(ids) else INF
    cols = defaultdict(list)
    for j in range(N + 1, P + 1):
        cols[px[j]].append(j)
    capU = {}
    for x, ids in cols.items():
        ids.sort(key=lambda j: py[j])
        for k, j in enumerate(ids):
            capU[j] = py[ids[k + 1]] - 1 if k + 1 < len(ids) else INF
    s = [px[i] + py[i] for i in range(P + 1)]
    # Dependencies: sx(i) needs sy(j) for s_j > s_i; sy(j) needs sx(i) for s_i >= s_j.
    # Process in decreasing s, right-movers before up-movers within equal s.
    order = sorted(range(1, P + 1), key=lambda i: (-s[i], 0 if i <= N else 1))
    ups_by_x = sorted(range(N + 1, P + 1), key=lambda j: px[j])
    rights_by_y = sorted(range(1, N + 1), key=lambda i: py[i])
    sx = [None] * (P + 1)
    sy = [None] * (P + 1)
    for p in order:
        if p <= N:
            best = capR[p]
            for j in ups_by_x:
                if px[j] <= px[p]:
                    continue
                if px[j] - 1 >= best:
                    break
                if py[j] > py[p] or s[j] <= s[p]:
                    continue
                if sy[j] is not None and sy[j] >= py[p]:
                    best = px[j] - 1
                    break
            sx[p] = best
        else:
            best = capU[p]
            for i in rights_by_y:
                if py[i] <= py[p]:
                    continue
                if py[i] - 1 >= best:
                    break
                if px[i] > px[p] or s[i] < s[p]:
                    continue
                if sx[i] is not None and sx[i] >= px[p]:
                    best = py[i] - 1
                    break
            sy[p] = best
    rowmap = {}
    for i in range(1, N + 1):
        rowmap.setdefault(py[i], []).append((px[i], sx[i], i))
    for y in rowmap:
        rowmap[y].sort()
    colmap = {}
    for j in range(N + 1, P + 1):
        colmap.setdefault(px[j], []).append((py[j], sy[j], j))
    for x in colmap:
        colmap[x].sort()
    out = []
    for A, B in queries:
        ans = 0
        lst = rowmap.get(B)
        if lst:
            idx = bisect.bisect_right(lst, (A, INF, INF)) - 1
            if idx >= 0 and lst[idx][1] >= A:
                ans = lst[idx][2]
        if ans == 0:
            lst = colmap.get(A)
            if lst:
                idx = bisect.bisect_right(lst, (B, INF, INF)) - 1
                if idx >= 0 and lst[idx][1] >= B:
                    ans = lst[idx][2]
        out.append(ans)
    return out


def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 3:
        return
    N, M, Q = data[0], data[1], data[2]
    p = 3
    starts = []
    for _ in range(N + M):
        starts.append((data[p], data[p + 1]))
        p += 2
    queries = []
    for _ in range(Q):
        queries.append((data[p], data[p + 1]))
        p += 2
    ans = fast_answer(N, M, starts, queries)
    sys.stdout.write("\n".join(map(str, ans)))


if __name__ == "__main__":
    solve()
