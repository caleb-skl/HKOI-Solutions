import sys
sys.setrecursionlimit(300000)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = [0] + data[2:2 + n]
    idx = 2 + n
    seg = [0] * (4 * n + 4)
    lazy = [0] * (4 * n + 4)

    def build(node, l, r):
        if l == r:
            seg[node] = a[l]
            return
        mid = (l + r) // 2
        build(node * 2, l, mid)
        build(node * 2 + 1, mid + 1, r)
        seg[node] = seg[node * 2] + seg[node * 2 + 1]

    def apply(node, l, r, v):
        seg[node] += v * (r - l + 1)
        lazy[node] += v

    def push(node, l, r):
        if lazy[node] and l != r:
            mid = (l + r) // 2
            apply(node * 2, l, mid, lazy[node])
            apply(node * 2 + 1, mid + 1, r, lazy[node])
        lazy[node] = 0

    def update(node, l, r, ql, qr, v):
        if ql <= l and r <= qr:
            apply(node, l, r, v)
            return
        push(node, l, r)
        mid = (l + r) // 2
        if ql <= mid:
            update(node * 2, l, mid, ql, qr, v)
        if qr > mid:
            update(node * 2 + 1, mid + 1, r, ql, qr, v)
        seg[node] = seg[node * 2] + seg[node * 2 + 1]

    def query(node, l, r, ql, qr):
        if ql <= l and r <= qr:
            return seg[node]
        push(node, l, r)
        mid = (l + r) // 2
        total = 0
        if ql <= mid:
            total += query(node * 2, l, mid, ql, qr)
        if qr > mid:
            total += query(node * 2 + 1, mid + 1, r, ql, qr)
        return total

    build(1, 1, n)
    out = []
    for _ in range(q):
        t = data[idx]
        if t == 1:
            l, r, x = data[idx + 1], data[idx + 2], data[idx + 3]
            idx += 4
            update(1, 1, n, l, r, x)
        else:
            l, r = data[idx + 1], data[idx + 2]
            idx += 3
            out.append(str(query(1, 1, n, l, r)))
    sys.stdout.write("\n".join(out))

main()
