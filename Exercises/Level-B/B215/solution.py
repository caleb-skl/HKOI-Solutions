import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, k = data[0], data[1], data[2]
    hubs = data[3:3 + k]
    edges = []
    idx = 3 + k
    for _ in range(m):
        edges.append((data[idx + 2], data[idx], data[idx + 1]))
        idx += 3
    edges.sort()
    parent = list(range(n + 1))
    size = [1] * (n + 1)

    def find(v):
        while parent[v] != v:
            parent[v] = parent[parent[v]]
            v = parent[v]
        return v

    def union(x, y):
        rx, ry = find(x), find(y)
        if rx == ry:
            return False
        if size[rx] < size[ry]:
            rx, ry = ry, rx
        parent[ry] = rx
        size[rx] += size[ry]
        return True

    # Contract all hubs into one super node: they start in a single set,
    # so no edge between hubs is ever needed.
    for h in hubs[1:]:
        union(hubs[0], h)
    total = 0
    for w, u, v in edges:
        if union(u, v):
            total += w
    print(total)

main()
