import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    g = [[] for _ in range(n + 1)]
    gr = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(m):
        u, v = data[idx], data[idx + 1]
        idx += 2
        g[u].append(v)
        gr[v].append(u)
    # Kosaraju, first pass: finishing order (iterative DFS).
    visited = [False] * (n + 1)
    order = []
    for s in range(1, n + 1):
        if visited[s]:
            continue
        visited[s] = True
        stack = [(s, iter(g[s]))]
        while stack:
            v, it = stack[-1]
            descended = False
            for w in it:
                if not visited[w]:
                    visited[w] = True
                    stack.append((w, iter(g[w])))
                    descended = True
                    break
            if not descended:
                order.append(v)
                stack.pop()
    # Second pass on the reversed graph, in reverse finishing order.
    comp = [0] * (n + 1)
    comps = []
    for s in reversed(order):
        if comp[s]:
            continue
        cid = len(comps) + 1
        members = []
        comp[s] = cid
        stack = [s]
        while stack:
            v = stack.pop()
            members.append(v)
            for w in gr[v]:
                if not comp[w]:
                    comp[w] = cid
                    stack.append(w)
        members.sort()
        comps.append(members)
    comps.sort(key=lambda ms: ms[0])
    out = [str(len(comps))]
    for members in comps:
        out.append(str(len(members)) + " " + " ".join(map(str, members)))
    sys.stdout.write("\n".join(out))

main()
