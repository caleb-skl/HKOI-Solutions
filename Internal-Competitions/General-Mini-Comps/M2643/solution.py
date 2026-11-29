import sys
import os
sys.setrecursionlimit(1 << 25)

def sign_of_terms(terms):
    """terms: list of (coef, exp) meaning coef * 2**exp. Return -1, 0 or 1.
    Exact: equal exponents are combined, then exponents are folded from the
    top; the fold stops early once the remaining tail (bounded by the total
    absolute coefficient sum) cannot change the sign."""
    if not terms:
        return 0
    comb = {}
    for c, e in terms:
        if c:
            comb[e] = comb.get(e, 0) + c
    items = [(e, c) for e, c in comb.items() if c != 0]
    if not items:
        return 0
    items.sort(reverse=True)
    total = sum(abs(c) for _, c in items)  # < 2**64 for the given limits
    r = items[0][1]
    e_cur = items[0][0]
    for idx in range(1, len(items)):
        e, c = items[idx]
        gap = e_cur - e
        if r != 0 and gap + abs(r).bit_length() - 1 >= 65:
            return 1 if r > 0 else -1
        r = (r << gap) + c
        e_cur = e
    return (r > 0) - (r < 0)

def solve() -> None:
    if os.path.exists("posneg.in"):
        with open("posneg.in") as f:
            data = list(map(int, f.read().split()))
        out = open("posneg.out", "w")
    else:
        data = list(map(int, sys.stdin.buffer.read().split()))
        out = sys.stdout
    it = iter(data)
    _case_no = next(it, 0)
    t = next(it, 0)
    answers = []
    for _ in range(t):
        n = next(it); q = next(it)
        adj = [[] for _ in range(n + 1)]
        for _ in range(n - 1):
            u = next(it); v = next(it); x = next(it); y = next(it)
            adj[u].append((v, x, y))
            adj[v].append((u, x, y))
        # root the tree at 1: parent, depth, edge-to-parent, binary lifting
        log = max(1, n.bit_length())
        up = [[0] * (n + 1) for _ in range(log)]
        depth = [0] * (n + 1)
        ex = [0] * (n + 1)  # X of edge to parent
        ey = [0] * (n + 1)  # Y of edge to parent
        order = [1]
        up[0][1] = 1
        seen = [False] * (n + 1)
        seen[1] = True
        for u in order:
            for v, x, y in adj[u]:
                if not seen[v]:
                    seen[v] = True
                    depth[v] = depth[u] + 1
                    up[0][v] = u
                    ex[v] = x
                    ey[v] = y
                    order.append(v)
        for k in range(1, log):
            row, prev = up[k], up[k - 1]
            for v in range(1, n + 1):
                row[v] = prev[prev[v]]
        def lca(a, b):
            if depth[a] < depth[b]:
                a, b = b, a
            diff = depth[a] - depth[b]
            bit = 0
            while diff:
                if diff & 1:
                    a = up[bit][a]
                diff >>= 1
                bit += 1
            if a == b:
                return a
            for k in range(log - 1, -1, -1):
                if up[k][a] != up[k][b]:
                    a = up[k][a]
                    b = up[k][b]
            return up[0][a]
        for _ in range(q):
            a = next(it); b = next(it)
            if a == b:
                answers.append("0")
                continue
            w = lca(a, b)
            terms = []
            j = 0
            u = a
            while u != w:
                terms.append((ex[u], ey[u] + j + 1))
                j += 1
                u = up[0][u]
            down = []
            u = b
            while u != w:
                down.append(u)
                u = up[0][u]
            for u in reversed(down):
                terms.append((ex[u], ey[u] + j + 1))
                j += 1
            s = sign_of_terms(terms)
            answers.append("+" if s > 0 else ("-" if s < 0 else "0"))
    out.write("\n".join(answers) + ("\n" if answers else ""))
    if out is not sys.stdout:
        out.close()

if __name__ == "__main__":
    solve()
