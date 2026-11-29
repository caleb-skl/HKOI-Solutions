import sys

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    parents = data[2:2 + (n - 1)]
    parent = [0] * (n + 1)
    children = [[] for _ in range(n + 1)]
    for v in range(2, n + 1):
        p = parents[v - 2]
        parent[v] = p
        children[p].append(v)  # v increases, so children stay in increasing order
    active = [True] * (n + 1)  # active[v]: pipe between v and its parent is unblocked
    sz = [1] * (n + 1)         # sz[v]: size of v's pour order (active subtree)
    for v in range(n, 1, -1):
        if active[v]:
            sz[parent[v]] += sz[v]
    out = []
    idx = 2 + (n - 1)
    for _ in range(q):
        t = data[idx]; idx += 1
        if t == 2:
            v = data[idx]; idx += 1
            delta = -sz[v] if active[v] else sz[v]
            active[v] = not active[v]
            u = parent[v]
            while u >= 1:
                sz[u] += delta
                if not active[u]:
                    break  # the pipe above u is blocked: the change stops here
                u = parent[u]
        else:
            u = data[idx]; k = data[idx + 1]; idx += 2
            # walk down the pour order: post-order over active children
            while True:
                descended = False
                for c in children[u]:
                    if not active[c]:
                        continue
                    if k > sz[c]:
                        k -= sz[c]
                    else:
                        u = c
                        descended = True
                        break
                if not descended:
                    out.append(str(u))
                    break
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))

if __name__ == "__main__":
    solve()
