import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for eid in range(m):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append((v, eid))
        adj[v].append((u, eid))
    # Iterative DFS computing discovery times and lowlink values.
    disc = [0] * (n + 1)
    low = [0] * (n + 1)
    parent_edge = [-1] * (n + 1)
    parent = [0] * (n + 1)
    timer = 0
    for start in range(1, n + 1):
        if disc[start]:
            continue
        timer += 1
        disc[start] = low[start] = timer
        stack = [(start, iter(adj[start]))]
        while stack:
            v, it = stack[-1]
            descended = False
            for w, eid in it:
                if eid == parent_edge[v]:
                    continue
                if disc[w]:
                    if disc[w] < low[v]:
                        low[v] = disc[w]
                else:
                    parent[w] = v
                    parent_edge[w] = eid
                    timer += 1
                    disc[w] = low[w] = timer
                    stack.append((w, iter(adj[w])))
                    descended = True
                    break
            if not descended:
                stack.pop()
                p = parent[v]
                if p and low[v] < low[p]:
                    low[p] = low[v]
    # A tree edge (parent[v], v) is a bridge iff low[v] > disc[parent[v]].
    bridges = sorted(parent_edge[v] + 1 for v in range(1, n + 1)
                     if parent[v] and low[v] > disc[parent[v]])
    out = [str(len(bridges))]
    if bridges:
        out.append(" ".join(map(str, bridges)))
    sys.stdout.write("\n".join(out))

main()
