import sys
sys.setrecursionlimit(1 << 25)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, K = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(n - 1):
        u, v, w = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        adj[u].append((v, w))
        adj[v].append((u, w))
    removed = [False] * (n + 1)
    sub_size = [0] * (n + 1)

    def compute_sizes(entry):
        stack = [entry]
        parent = {entry: 0}
        order = [entry]
        while stack:
            v = stack.pop()
            for w, _ in adj[v]:
                if w != parent[v] and not removed[w]:
                    parent[w] = v
                    stack.append(w)
                    order.append(w)
        for v in reversed(order):
            sz = 1
            for w, _ in adj[v]:
                if w != parent[v] and not removed[w]:
                    sz += sub_size[w]
            sub_size[v] = sz
        return order, parent

    def find_centroid(entry):
        order, parent = compute_sizes(entry)
        total = len(order)
        for v in order:
            if all(sub_size[w] <= total // 2 for w, _ in adj[v]
                   if w != parent[v] and not removed[w]) and total - sub_size[v] <= total // 2:
                return v
        return entry

    def collect(entry, start_dist, centroid):
        # All distances from the centroid into this subtree; the centroid
        # itself is treated as the parent of the entry node so the walk
        # never steps back into it.
        dists = []
        stack = [(entry, start_dist, centroid)]
        while stack:
            v, d, p = stack.pop()
            dists.append(d)
            for w, wt in adj[v]:
                if w != p and not removed[w]:
                    stack.append((w, d + wt, v))
        return dists

    answer = 0

    def solve(entry):
        nonlocal answer
        c = find_centroid(entry)
        freq = {0: 1}
        for w, wt in adj[c]:
            if removed[w]:
                continue
            dists = collect(w, wt, c)
            for d in dists:
                answer += freq.get(K - d, 0)
            for d in dists:
                freq[d] = freq.get(d, 0) + 1
        removed[c] = True
        for w, _ in adj[c]:
            if not removed[w]:
                solve(w)

    solve(1)
    print(answer)

main()
