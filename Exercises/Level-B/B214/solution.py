import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    edges = []
    idx = 2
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

    out = []
    for w, u, v in edges:
        ru, rv = find(u), find(v)
        if ru != rv:
            if size[ru] < size[rv]:
                ru, rv = rv, ru
            parent[rv] = ru
            size[ru] += size[rv]
            out.append(f"{u} {v}")
            if len(out) == n - 1:
                break
    sys.stdout.write("\n".join(out))

main()
