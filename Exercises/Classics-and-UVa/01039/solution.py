import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    n, root = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    vals = data[2:]
    for i in range(n - 1):
        u, v = vals[2 * i], vals[2 * i + 1]
        adj[u].append(v)
        adj[v].append(u)
    for lst in adj:
        lst.sort()
    order = []
    stack = [(root, 0)]
    while stack:
        node, parent = stack.pop()
        order.append(node)
        for nb in adj[node]:
            if nb != parent:
                stack.append((nb, node))
    # `order` is a root-first traversal with children in ascending order;
    # reversing it gives the postorder traversal.
    order.reverse()
    sys.stdout.write(" ".join(map(str, order)))

main()
