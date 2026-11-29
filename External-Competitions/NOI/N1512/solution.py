# NOI 2015 "軟件包管理器" (Software Package Manager).
# Dependencies form a tree rooted at 0 (Euler tour
# flattens each subtree to an interval). Install(x)
# walks from x up through uninstalled ancestors only
# (each is then marked, so the total upward walking is
# amortised). Uninstall(x) must clear the installed
# nodes of x's subtree: they are kept in a sorted set
# keyed by Euler position, so exactly the cleared
# nodes are visited. A Fenwick tree over the Euler
# order gives the installed count of any subtree.

import sys
from bisect import bisect_left, insort

def solve():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))
    children = [[] for _ in range(n)]
    parent = [-1] * n
    for i in range(1, n):
        d = int(next(it))
        parent[i] = d
        children[d].append(i)
    tin = [0] * n
    tout = [0] * n
    euler = [0] * n
    timer = 0
    stack = [(0, 0)]
    while stack:
        u, idx = stack[-1]
        if idx == 0:
            tin[u] = timer
            euler[timer] = u
            timer += 1
        if idx < len(children[u]):
            stack[-1] = (u, idx + 1)
            stack.append((children[u][idx], 0))
        else:
            tout[u] = timer - 1
            stack.pop()
    bit = [0] * (n + 1)
    def bit_add(i, delta):
        i += 1
        while i <= n:
            bit[i] += delta
            i += i & -i
    def bit_sum(i):
        i += 1
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & -i
        return s
    def range_sum(l, r):
        return bit_sum(r) - (bit_sum(l - 1) if l > 0 else 0)
    installed = [False] * n
    inset = []  # sorted Euler positions of installed nodes
    out = []
    q = int(next(it))
    for _ in range(q):
        op = next(it).decode()
        x = int(next(it))
        if op == "install":
            cnt = 0
            u = x
            while u != -1 and not installed[u]:
                installed[u] = True
                bit_add(tin[u], 1)
                insort(inset, tin[u])
                cnt += 1
                u = parent[u]
            out.append(str(cnt))
        else:
            l, r = tin[x], tout[x]
            cnt = range_sum(l, r)
            i = bisect_left(inset, l)
            while i < len(inset) and inset[i] <= r:
                u = euler[inset[i]]
                installed[u] = False
                bit_add(inset[i], -1)
                inset.pop(i)
            out.append(str(cnt))
    sys.stdout.write("\n".join(out) + "\n")

solve()
