# NOI 2015 "程序自動分析" (Program Auto-Analysis).
# Process every equality condition with a disjoint-set
# union (indices up to 1e9 are compressed); afterwards
# any inequality condition whose endpoints lie in one
# class makes the whole test case unsatisfiable.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    t = next(it)
    out = []
    for _ in range(t):
        n = next(it)
        conds = []
        vals = []
        for _ in range(n):
            i, j, e = next(it), next(it), next(it)
            conds.append((i, j, e))
            vals.append(i)
            vals.append(j)
        comp = {v: k for k, v in enumerate(sorted(set(vals)))}
        parent = list(range(len(comp)))
        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x
        for i, j, e in conds:
            if e == 1:
                ri, rj = find(comp[i]), find(comp[j])
                if ri != rj:
                    parent[ri] = rj
        ok = True
        for i, j, e in conds:
            if e == 0 and find(comp[i]) == find(comp[j]):
                ok = False
                break
        out.append("YES" if ok else "NO")
    sys.stdout.write("\n".join(out) + "\n")

solve()
