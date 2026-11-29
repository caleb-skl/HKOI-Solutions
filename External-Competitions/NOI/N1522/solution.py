# NOI 2015 "品酒大會" (Wine Tasting).
# Cups p, q are r-similar iff the suffixes at p and q
# share a prefix of length >= r, i.e. LCP(p, q) >= r.
# Build the suffix array (doubling algorithm) and the
# LCP array (Kasai). Sweep a threshold t from high to
# low: adjacent suffixes in SA order whose LCP >= t
# become connected, so maintain DSU components of
# suffixes linked by LCP edges of value >= t. In each
# component every pair has LCP >= t (min edge on the
# SA interval), and the pairs with LCP exactly >= t
# are counted componentwise. Per component keep the
# pair count C(size, 2) and the best product of two
# a-values (from the two largest and two smallest
# values in the component). Filling the answers for
# all r between successive distinct LCP values gives
# every line. r = 0 uses the whole set at once.

import sys

def build_sa(s):
    n = len(s)
    sa = list(range(n))
    rank = [ord(c) for c in s]
    tmp = [0] * n
    k = 1
    while True:
        sa.sort(key=lambda i: (rank[i], rank[i + k] if i + k < n else -1))
        tmp[sa[0]] = 0
        for i in range(1, n):
            a, b = sa[i - 1], sa[i]
            tmp[b] = tmp[a] + ((rank[a], rank[a + k] if a + k < n else -1) <
                               (rank[b], rank[b + k] if b + k < n else -1))
        rank = tmp[:]
        if rank[sa[-1]] == n - 1:
            return sa
        k <<= 1

def build_lcp(s, sa):
    n = len(s)
    rank = [0] * n
    for i, p in enumerate(sa):
        rank[p] = i
    lcp = [0] * (n - 1)
    h = 0
    for i in range(n):
        r = rank[i]
        if r == 0:
            continue
        j = sa[r - 1]
        while i + h < n and j + h < n and s[i + h] == s[j + h]:
            h += 1
        lcp[r - 1] = h
        if h:
            h -= 1
    return lcp

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    S = data[1].strip()
    a = list(map(int, data[2:2 + n]))
    if n == 1:
        print("0 0")
        return
    sa = build_sa(S)
    lcp = build_lcp(S, sa)
    parent = list(range(n))
    size = [1] * n
    # per component: sorted extremes of a-values (as multisets via lists)
    hi = [[a[sa[i]]] for i in range(n)]   # up to 2 largest
    lo = [[a[sa[i]]] for i in range(n)]   # up to 2 smallest
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    def best_of(vals_hi, vals_lo):
        cand = None
        if len(vals_hi) >= 2:
            cand = vals_hi[0] * vals_hi[1]
        if len(vals_lo) >= 2:
            v = vals_lo[0] * vals_lo[1]
            cand = v if cand is None else max(cand, v)
        return cand
    total_pairs = 0
    best_prod = None
    def comp_stats(r):
        s = size[r]
        return s * (s - 1) // 2, best_of(hi[r], lo[r])
    # answers indexed by r; fill from the top down
    ans = [None] * n
    order = sorted(range(n - 1), key=lambda i: -lcp[i])
    cur = n  # current threshold band start (exclusive)
    idx = 0
    def record(upto):
        # fill ans[r] for upto <= r < cur with current totals
        nonlocal cur
        for r in range(upto, cur):
            ans[r] = (total_pairs, best_prod if total_pairs else 0)
        cur = upto
    while idx < len(order):
        t = lcp[order[idx]]
        record(t + 1)
        while idx < len(order) and lcp[order[idx]] == t:
            i = order[idx]
            idx += 1
            ra, rb = find(i), find(i + 1)
            if ra == rb:
                continue
            for r_ in (ra, rb):
                p_, b_ = comp_stats(r_)
                total_pairs -= p_
                if b_ is not None:
                    pass
            # merge rb into ra
            parent[rb] = ra
            size[ra] += size[rb]
            hi[ra] = sorted(hi[ra] + hi[rb], reverse=True)[:2]
            lo[ra] = sorted(lo[ra] + lo[rb])[:2]
            p_, b_ = comp_stats(ra)
            total_pairs += p_
            # recompute global best from scratch over roots is too slow;
            # maintain it incrementally below instead
        # recompute best over all components after each band
        best_prod = None
        seen_roots = set()
        for i in range(n):
            r_ = find(i)
            if r_ not in seen_roots:
                seen_roots.add(r_)
                _, b_ = comp_stats(r_)
                if b_ is not None:
                    best_prod = b_ if best_prod is None else max(best_prod, b_)
    record(1)
    # r = 0: all pairs
    allv = sorted(a)
    bp = max(allv[0] * allv[1], allv[-1] * allv[-2])
    ans[0] = (n * (n - 1) // 2, bp)
    out = []
    for r in range(n):
        c, b = ans[r]
        out.append(f"{c} {b}")
    sys.stdout.write("\n".join(out) + "\n")

solve()
