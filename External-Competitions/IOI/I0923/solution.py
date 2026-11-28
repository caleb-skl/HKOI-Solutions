# IOI 2009 "Regions" (HKOI version).
# Query (r1, r2): the number of pairs (a, b) with a in region
# r1, b in region r2, and a a proper ancestor (manager) of b.
# (The sample pins down this pair-counting reading: query
# (1, 3) = 3 counts employee 1 once for each of the three
# region-3 employees below him.)
# Method: Euler tour tin/tout. For every region keep the
# sorted tin list of its members and the member list itself.
# For a query with r1 light (few members), sum over a in r1
# of the number of r2-members in a's subtree by binary
# search. Heavy regions as r1 are precomputed against all
# regions in one pass each.
# Input note: employee 1 is the director; the sample shows
# his line holds only H_1. The parser accepts both that
# format and full (S_i, H_i) pairs for every employee,
# distinguished by the total token count.

import sys
import math
from bisect import bisect_left, bisect_right

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, R, Q = data[0], data[1], data[2]
    rest = data[3:]
    sup = [0] * (n + 1)
    reg = [0] * (n + 1)
    if len(rest) == (2 * n - 1) + 2 * Q:
        reg[1] = rest[0]
        k = 1
        for i in range(2, n + 1):
            sup[i] = rest[k]
            reg[i] = rest[k + 1]
            k += 2
        queries = rest[k:]
    else:
        k = 0
        for i in range(1, n + 1):
            sup[i] = rest[k]
            reg[i] = rest[k + 1]
            k += 2
        queries = rest[k:]
    children = [[] for _ in range(n + 1)]
    root = 1
    for i in range(1, n + 1):
        if sup[i] == 0:
            root = i
        else:
            children[sup[i]].append(i)
    tin = [0] * (n + 1)
    tout = [0] * (n + 1)
    timer = 0
    stack = [(root, 0)]
    while stack:
        node, idx = stack[-1]
        if idx == 0:
            tin[node] = timer
            timer += 1
        if idx < len(children[node]):
            stack[-1] = (node, idx + 1)
            stack.append((children[node][idx], 0))
        else:
            tout[node] = timer - 1
            stack.pop()
    members = {}
    member_tins = {}
    for i in range(1, n + 1):
        members.setdefault(reg[i], []).append(i)
        member_tins.setdefault(reg[i], []).append(tin[i])
    for lst in member_tins.values():
        lst.sort()
    THRESH = max(1, int(math.sqrt(n)))
    heavy = {r for r, lst in members.items() if len(lst) > THRESH}
    precomp = {}
    for hr in heavy:
        # ans[r2] = sum over a in hr of the number of members
        # of r2 in a's subtree (proper descendants only)
        cnt = {}
        for a in members[hr]:
            lo, hi = tin[a], tout[a]
            for i in range(1, n + 1):
                if lo < tin[i] <= hi:
                    cnt[reg[i]] = cnt.get(reg[i], 0) + 1
        precomp[hr] = cnt
    out = []
    empty = []
    for qi in range(Q):
        r1, r2 = queries[2 * qi], queries[2 * qi + 1]
        if r1 in precomp:
            out.append(str(precomp[r1].get(r2, 0)))
            continue
        tins2 = member_tins.get(r2, empty)
        total = 0
        for a in members.get(r1, empty):
            total += (bisect_right(tins2, tout[a])
                      - bisect_left(tins2, tin[a]))
            if reg[a] == r2:
                total -= 1  # a is not its own proper ancestor
        out.append(str(total))
    sys.stdout.write("\n".join(out) + "\n")

solve()
