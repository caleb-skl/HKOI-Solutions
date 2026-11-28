import sys
sys.setrecursionlimit(1 << 25)

# IOI 2017 "Toy Train" (HKOI version). As the statement itself notes,
# the train starting at station i can move forever iff i can reach a
# directed cycle that contains a charging station: any approach walk
# can be shortened to a simple path plus a segment of the cycle, which
# is at most n - 1 tracks, so the battery (n tracks) always suffices.
# Compute SCCs (iterative Kosaraju); a cyclic SCC containing a
# charging station is a target; answer 1 for every station that can
# reach a target.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    a = data[2:2 + n]
    vals = data[2 + n:]
    adj = [[] for _ in range(n)]
    radj = [[] for _ in range(n)]
    for i in range(0, 2 * m, 2):
        if i + 1 >= len(vals):
            break
        u, v = vals[i], vals[i + 1]
        adj[u].append(v)
        radj[v].append(u)
    # Kosaraju first pass: finishing order (iterative)
    seen = bytearray(n)
    order = []
    for s in range(n):
        if seen[s]:
            continue
        seen[s] = 1
        stack = [(s, 0)]
        while stack:
            u, ei = stack[-1]
            if ei < len(adj[u]):
                stack[-1] = (u, ei + 1)
                v = adj[u][ei]
                if not seen[v]:
                    seen[v] = 1
                    stack.append((v, 0))
            else:
                order.append(u)
                stack.pop()
    # second pass: component ids on the reversed graph
    comp = [-1] * n
    ncomp = 0
    for s in reversed(order):
        if comp[s] != -1:
            continue
        comp[s] = ncomp
        stack = [s]
        while stack:
            u = stack.pop()
            for v in radj[u]:
                if comp[v] == -1:
                    comp[v] = ncomp
                    stack.append(v)
        ncomp += 1
    comp_size = [0] * ncomp
    for c in comp:
        comp_size[c] += 1
    cyclic = [sz > 1 for sz in comp_size]
    for u in range(n):
        for v in adj[u]:
            if v == u:
                cyclic[comp[u]] = True
    target_comp = [False] * ncomp
    for i in range(n):
        if a[i] == 1 and cyclic[comp[i]]:
            target_comp[comp[i]] = True
    # stations that can reach a target: BFS on the reversed graph from
    # all stations in target components
    good = bytearray(n)
    stack = []
    for i in range(n):
        if target_comp[comp[i]]:
            good[i] = 1
            stack.append(i)
    while stack:
        u = stack.pop()
        for v in radj[u]:
            if not good[v]:
                good[v] = 1
                stack.append(v)
    sys.stdout.write(" ".join(str(x) for x in good))

solve()
