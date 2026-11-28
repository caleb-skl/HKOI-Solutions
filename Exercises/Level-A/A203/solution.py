import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = [0] + data[2:2 + n]
    idx = 2 + n
    adj = [[] for _ in range(n + 1)]
    for _ in range(n - 1):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)
    # Euler tour: the subtree of x becomes the contiguous range [tin[x], tout[x]].
    tin = [0] * (n + 1)
    tout = [0] * (n + 1)
    euler = [0] * (n + 1)
    timer = 0
    stack = [(1, 0, iter(adj[1]))]
    tin[1] = 1
    timer = 1
    euler[1] = a[1]
    parent = [0] * (n + 1)
    parent[1] = -1
    stack = [(1, iter(adj[1]))]
    while stack:
        v, it = stack[-1]
        advanced = False
        for w in it:
            if w == parent[v]:
                continue
            parent[w] = v
            timer += 1
            tin[w] = timer
            euler[timer] = a[w]
            stack.append((w, iter(adj[w])))
            advanced = True
            break
        if not advanced:
            tout[v] = timer
            stack.pop()
    # Iterative segment tree for range maximum with point assignment.
    size = 1
    while size < n + 1:
        size *= 2
    seg = [0] * (2 * size)
    for i in range(1, n + 1):
        seg[size + i] = euler[i]
    for i in range(size - 1, 0, -1):
        seg[i] = seg[2 * i] if seg[2 * i] >= seg[2 * i + 1] else seg[2 * i + 1]

    def point_set(pos, val):
        p = size + pos
        seg[p] = val
        p //= 2
        while p:
            seg[p] = seg[2 * p] if seg[2 * p] >= seg[2 * p + 1] else seg[2 * p + 1]
            p //= 2

    def range_max(l, r):
        l += size
        r += size
        res = 0
        while l <= r:
            if l % 2 == 1:
                if seg[l] > res:
                    res = seg[l]
                l += 1
            if r % 2 == 0:
                if seg[r] > res:
                    res = seg[r]
                r -= 1
            l //= 2
            r //= 2
        return res

    out = []
    for _ in range(q):
        t = data[idx]
        if t == 1:
            x, y = data[idx + 1], data[idx + 2]
            idx += 3
            point_set(tin[x], y)
        else:
            x = data[idx + 1]
            idx += 2
            out.append(str(range_max(tin[x], tout[x])))
    sys.stdout.write("\n".join(out))

main()
