import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(n - 1):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)
    LOG = (n).bit_length()
    up = [[0] * (n + 1) for _ in range(LOG)]
    depth = [0] * (n + 1)
    seen = [False] * (n + 1)
    seen[1] = True
    dq = deque([1])
    order = [1]
    while dq:
        v = dq.popleft()
        for w in adj[v]:
            if not seen[w]:
                seen[w] = True
                depth[w] = depth[v] + 1
                up[0][w] = v
                dq.append(w)
                order.append(w)
    for j in range(1, LOG):
        upj = up[j]
        upjm1 = up[j - 1]
        for v in range(1, n + 1):
            anc = upjm1[v]
            upj[v] = upjm1[anc] if anc else 0
    out = []
    for _ in range(q):
        u, k = data[idx], data[idx + 1]
        idx += 2
        if k > depth[u]:
            out.append("-1")
            continue
        bit = 0
        while k:
            if k & 1:
                u = up[bit][u]
            k >>= 1
            bit += 1
        out.append(str(u))
    sys.stdout.write("\n".join(out))

main()
