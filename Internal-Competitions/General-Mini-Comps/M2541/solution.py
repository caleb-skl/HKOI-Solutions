import sys
from collections import defaultdict

# M2541 Time Travelling (file I/O: travel.in / travel.out; stdin/stdout
# are used when travel.in is absent). Command i creates version i from
# version t_i by adding a road, removing a road, or asking whether two
# nodes are connected. The versions form a tree. A road added at
# version a is present in a's subtree except in the subtrees of the
# versions that remove it (re-additions inside those subtrees start
# new presence regions), so each presence region is a subtree minus a
# few nested subtrees, which decomposes into O(depth) nodes of a
# segment tree over the version tree's Euler tour. A DFS over that
# segment tree with a rollback DSU adds each road exactly on its
# presence region; a second DFS over the version tree reads off the
# answers in segment-tree order.

def solve() -> None:
    try:
        with open("travel.in", "rb") as f:
            data = list(map(int, f.read().split()))
        out_name = "travel.out"
    except OSError:
        data = list(map(int, sys.stdin.buffer.read().split()))
        out_name = None
    if not data:
        return
    n, q = data[0], data[1]
    ops = [None] * (q + 1)
    children = [[] for _ in range(q + 1)]
    pos = 2
    for i in range(1, q + 1):
        typ = data[pos]; t = data[pos + 1]; u = data[pos + 2] - 1; v = data[pos + 3] - 1
        pos += 4
        if u > v:
            u, v = v, u
        ops[i] = (typ, t, u, v)
        children[t].append(i)
    # Euler tour of the version tree; euler[tin] = version
    tin = [0] * (q + 1); tout = [0] * (q + 1); euler = [0] * (q + 1)
    timer = 0
    stack = [(0, 0)]
    while stack:
        node, state = stack.pop()
        if state == 0:
            tin[node] = timer; euler[timer] = node; timer += 1
            stack.append((node, 1))
            for ch in children[node]:
                stack.append((ch, 0))
        else:
            tout[node] = timer - 1
    # presence pieces per road: (add_version, [removal versions...])
    road_ops = defaultdict(list)
    for i in range(1, q + 1):
        typ, t, u, v = ops[i]
        if typ in (1, 2):
            road_ops[(u, v)].append(i)
    seg = defaultdict(list)  # segment-tree node -> list of (u, v)
    def decompose(lo, hi, excl_sorted, u, v):
        # add road (u, v) to segment nodes covering [lo, hi] minus the
        # excluded sub-intervals (sorted, disjoint, nested inside)
        points = [lo]
        for (a, b) in excl_sorted:
            points.append(a)
            if b + 1 <= hi:
                points.append(b + 1)
        points.append(hi + 1)
        points = sorted(set(points))
        for k in range(len(points) - 1):
            seg_lo, seg_hi = points[k], points[k + 1] - 1
            if seg_lo > seg_hi:
                continue
            # skip pieces that fall inside an exclusion
            inside = False
            for (a, b) in excl_sorted:
                if a <= seg_lo <= b:
                    inside = True
                    break
            if inside:
                continue
            add_seg(1, 0, q, seg_lo, seg_hi, u, v)
    def add_seg(node, nl, nr, lo, hi, u, v):
        if lo <= nl and nr <= hi:
            seg[node].append((u, v))
            return
        mid = (nl + nr) // 2
        if lo <= mid:
            add_seg(node * 2, nl, mid, lo, hi, u, v)
        if hi > mid:
            add_seg(node * 2 + 1, mid + 1, nr, lo, hi, u, v)
    for (u, v), vers in road_ops.items():
        vers.sort(key=lambda x: tin[x])
        # nesting stack of this road's op versions; a removal excludes
        # its subtree from the region of the add that encloses it
        st = []
        excl = defaultdict(list)  # add version -> [removal versions]
        adds = []
        for ver in vers:
            while st and tout[st[-1]] < tin[ver]:
                st.pop()
            if ops[ver][0] == 1:
                adds.append(ver)
            else:
                excl[st[-1]].append(ver)
            st.append(ver)
        for a in adds:
            ex = sorted((tin[r], tout[r]) for r in excl.get(a, ()))
            if not ex:
                add_seg(1, 0, q, tin[a], tout[a], u, v)
            else:
                decompose(tin[a], tout[a], ex, u, v)
    # rollback DSU
    parent = list(range(n)); size = [1] * n
    hist = []
    def find(x):
        while parent[x] != x:
            x = parent[x]
        return x
    def union(u, v):
        ru, rv = find(u), find(v)
        if ru == rv:
            hist.append(None)
            return
        if size[ru] < size[rv]:
            ru, rv = rv, ru
        hist.append((rv, parent[rv], ru, size[ru]))
        parent[rv] = ru
        size[ru] += size[rv]
    def rollback(to):
        while len(hist) > to:
            rec = hist.pop()
            if rec is None:
                continue
            rv, prv, ru, sz = rec
            parent[rv] = prv
            size[ru] = sz
    answers = {}
    def dfs_seg(node, nl, nr):
        snap = len(hist)
        for (u, v) in seg.get(node, ()):
            union(u, v)
        if nl == nr:
            ver = euler[nl]
            if ver > 0 and ops[ver][0] == 3:
                _, _, u, v = ops[ver]
                answers[ver] = 1 if find(u) == find(v) else 0
        else:
            mid = (nl + nr) // 2
            dfs_seg(node * 2, nl, mid)
            dfs_seg(node * 2 + 1, mid + 1, nr)
        rollback(snap)
    dfs_seg(1, 0, q)
    out_lines = [str(answers[i]) for i in range(1, q + 1) if i in answers]
    out = "\n".join(out_lines) + ("\n" if out_lines else "")
    if out_name:
        with open(out_name, "w") as f:
            f.write(out)
    else:
        sys.stdout.write(out)

if __name__ == "__main__":
    solve()
