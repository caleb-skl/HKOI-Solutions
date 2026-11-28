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
    disc = [0] * (n + 1)
    low = [0] * (n + 1)
    parent_edge = [-1] * (n + 1)
    parent = [0] * (n + 1)
    is_ap = [False] * (n + 1)
    timer = 0
    for start in range(1, n + 1):
        if disc[start]:
            continue
        timer += 1
        disc[start] = low[start] = timer
        root_children = 0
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
                    if v == start:
                        root_children += 1
                    timer += 1
                    disc[w] = low[w] = timer
                    stack.append((w, iter(adj[w])))
                    descended = True
                    break
            if not descended:
                stack.pop()
                p = parent[v]
                if p:
                    if low[v] < low[p]:
                        low[p] = low[v]
                    # Non-root articulation test, applied at the parent.
                    if parent[p] and low[v] >= disc[p]:
                        is_ap[p] = True
        if root_children > 1:
            is_ap[start] = True
    aps = [v for v in range(1, n + 1) if is_ap[v]]
    out = [str(len(aps))]
    if aps:
        out.append(" ".join(map(str, aps)))
    sys.stdout.write("\n".join(out))

main()
