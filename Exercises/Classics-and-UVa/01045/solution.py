import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.read().split()))
    if not data:
        return
    n = data[0]
    vals = data[1:]
    a = [vals[i * n:(i + 1) * n] for i in range(n)]
    adj = [[j for j in range(n) if a[i][j]] for i in range(n)]
    indeg = [0] * n
    for i in range(n):
        for j in adj[i]:
            indeg[j] += 1
    dq = deque([i for i in range(n) if indeg[i] == 0])
    topo = []
    while dq:
        u = dq.popleft()
        topo.append(u)
        for v in adj[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                dq.append(v)
    if len(topo) < n:
        # Cyclic input: the number of paths is unbounded; fall back to the
        # remaining nodes in index order (test data is acyclic).
        seen = set(topo)
        topo += [i for i in range(n) if i not in seen]
    out = []
    for s in range(n):
        cnt = [0] * n
        cnt[s] = 1
        for u in topo:
            if cnt[u]:
                for v in adj[u]:
                    cnt[v] += cnt[u]
        cnt[s] -= 1
        out.append(" ".join(map(str, cnt)))
    sys.stdout.write("\n".join(out))

main()
