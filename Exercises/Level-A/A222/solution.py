import sys
sys.setrecursionlimit(1 << 25)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(n - 1):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)
    # First pass: parent, depth, heavy child, subtree sizes (iterative DFS).
    parent = [0] * (n + 1)
    depth = [0] * (n + 1)
    heavy = [-1] * (n + 1)
    size = [0] * (n + 1)
    order = []
    stack = [1]
    parent[1] = -1
    while stack:
        v = stack.pop()
        order.append(v)
        for w in adj[v]:
            if w != parent[v]:
                parent[w] = v
                depth[w] = depth[v] + 1
                stack.append(w)
    for v in reversed(order):
        sz = 1
        max_sub = 0
        for w in adj[v]:
            if w != parent[v]:
                sz += size[w]
                if size[w] > max_sub:
                    max_sub = size[w]
                    heavy[v] = w
        size[v] = sz
    # Decompose: head and position (position of a node represents its edge
    # to its parent; the root's position is unused).
    head = [0] * (n + 1)
    pos = [0] * (n + 1)
    cur = 0
    stack = [(1, 1)]
    while stack:
        v, h = stack.pop()
        # Walk down the heavy path.
        while v != -1:
            head[v] = h
            cur += 1
            pos[v] = cur
            # Push light children; they start new chains.
            for w in adj[v]:
                if w != parent[v] and w != heavy[v]:
                    stack.append((w, w))
            v = heavy[v]
    # Fenwick pair for range add / range sum over the base array.
    bit1 = [0] * (n + 3)
    bit2 = [0] * (n + 3)

    def bit_add(bit, i, v):
        while i < len(bit):
            bit[i] += v
            i += i & -i

    def bit_sum(bit, i):
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & -i
        return s

    def range_add(l, r, v):
        # prefix(x) += v * x - v * (l - 1) for the B1/B2 formulation
        bit_add(bit1, l, v)
        bit_add(bit1, r + 1, -v)
        bit_add(bit2, l, v * (l - 1))
        bit_add(bit2, r + 1, -v * r)

    def prefix_sum(x):
        return bit_sum(bit1, x) * x - bit_sum(bit2, x)

    def range_sum(l, r):
        return prefix_sum(r) - prefix_sum(l - 1)

    def path_add(u, v, x):
        while head[u] != head[v]:
            if depth[head[u]] < depth[head[v]]:
                u, v = v, u
            range_add(pos[head[u]], pos[u], x)
            u = parent[head[u]]
        # Same chain: exclude the LCA itself (its position is its parent edge).
        if depth[u] > depth[v]:
            u, v = v, u
        # u is now the LCA
        if pos[u] + 1 <= pos[v]:
            range_add(pos[u] + 1, pos[v], x)

    def path_sum(u, v):
        total = 0
        while head[u] != head[v]:
            if depth[head[u]] < depth[head[v]]:
                u, v = v, u
            total += range_sum(pos[head[u]], pos[u])
            u = parent[head[u]]
        if depth[u] > depth[v]:
            u, v = v, u
        if pos[u] + 1 <= pos[v]:
            total += range_sum(pos[u] + 1, pos[v])
        return total

    out = []
    for _ in range(q):
        t = data[idx]
        if t == 1:
            u, v, x = data[idx + 1], data[idx + 2], data[idx + 3]
            idx += 4
            path_add(u, v, x)
        else:
            u, v = data[idx + 1], data[idx + 2]
            idx += 3
            out.append(str(path_sum(u, v)))
    sys.stdout.write("\n".join(out))

main()
