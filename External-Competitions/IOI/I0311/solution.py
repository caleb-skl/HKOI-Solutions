# IOI 2003 "Trail Maintenance".
# After each new trail, output the weight of the minimum
# spanning tree of all trails seen so far (-1 if the graph
# is not connected). The MST is maintained incrementally:
# a new edge either joins two trees of the current forest,
# or replaces the heaviest edge on the cycle it creates.

import sys

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, W = data[0], data[1]
    vals = data[2:]
    parent = list(range(n + 1))
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    adj = [[] for _ in range(n + 1)]
    total = 0
    edges_in_tree = 0
    out = []
    def max_edge_on_path(u, v):
        # BFS parent tracking in the current forest
        prev = {u: (0, 0)}
        stack = [u]
        for x in stack:
            if x == v:
                break
            for y, w in adj[x]:
                if y not in prev:
                    prev[y] = (x, w)
                    stack.append(y)
        best_w, best_a, best_b = -1, 0, 0
        x = v
        while x != u:
            px, w = prev[x]
            if w > best_w:
                best_w, best_a, best_b = w, px, x
            x = px
        return best_w, best_a, best_b
    for i in range(W):
        u, v, w = vals[3 * i], vals[3 * i + 1], vals[3 * i + 2]
        ru, rv = find(u), find(v)
        if ru != rv:
            parent[ru] = rv
            adj[u].append((v, w))
            adj[v].append((u, w))
            total += w
            edges_in_tree += 1
        else:
            bw, ba, bb = max_edge_on_path(u, v)
            if w < bw:
                adj[ba].remove((bb, bw))
                adj[bb].remove((ba, bw))
                adj[u].append((v, w))
                adj[v].append((u, w))
                total += w - bw
        out.append(str(total) if edges_in_tree == n - 1 else "-1")
    sys.stdout.write("\n".join(out) + "\n")

solve()
