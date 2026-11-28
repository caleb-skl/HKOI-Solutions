import sys
sys.setrecursionlimit(300000)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = data[2:2 + n]
    idx = 2 + n
    vals = sorted(set(a))
    rank = {v: i + 1 for i, v in enumerate(vals)}
    R = len(vals)
    # Persistent segment tree (chairman tree) over value ranks.
    left = [0]
    right = [0]
    cnt = [0]

    def update(prev, l, r, pos):
        node = len(cnt)
        left.append(left[prev])
        right.append(right[prev])
        cnt.append(cnt[prev] + 1)
        if l != r:
            mid = (l + r) // 2
            if pos <= mid:
                left[node] = update(left[prev], l, mid, pos)
            else:
                right[node] = update(right[prev], mid + 1, r, pos)
        return node

    roots = [0] * (n + 1)
    for i in range(1, n + 1):
        roots[i] = update(roots[i - 1], 1, R, rank[a[i - 1]])

    def kth(u, v, l, r, k):  # roots: v = prefix r, u = prefix l-1
        if l == r:
            return vals[l - 1]
        mid = (l + r) // 2
        left_count = cnt[left[v]] - cnt[left[u]]
        if k <= left_count:
            return kth(left[u], left[v], l, mid, k)
        return kth(right[u], right[v], mid + 1, r, k - left_count)

    out = []
    for _ in range(q):
        l, r, k = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        out.append(str(kth(roots[l - 1], roots[r], 1, R, k)))
    sys.stdout.write("\n".join(out))

main()
