import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    val = [0] + data[1:1 + n]
    idx = 1 + n
    adj = [[] for _ in range(n + 1)]
    for _ in range(n - 1):
        u, v = data[idx], data[idx + 1]
        idx += 2
        adj[u].append(v)
        adj[v].append(u)
    parent = [0] * (n + 1)
    order = []
    stack = [1]
    parent[1] = -1
    while stack:
        v = stack.pop()
        order.append(v)
        for w in adj[v]:
            if w != parent[v]:
                parent[w] = v
                stack.append(w)
    take = [0] * (n + 1)     # best in v's subtree when v is selected
    skip = [0] * (n + 1)     # best in v's subtree when v is not selected
    for v in reversed(order):
        t = val[v]
        s = 0
        for w in adj[v]:
            if w != parent[v]:
                t += skip[w]
                s += take[w] if take[w] > skip[w] else skip[w]
        take[v] = t
        skip[v] = s
    print(take[1] if take[1] > skip[1] else skip[1])

main()
