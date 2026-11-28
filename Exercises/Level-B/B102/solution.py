import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines or not lines[0].strip():
        return
    first = lines[0].split()
    n, q = int(first[0]), int(first[1])
    parent = list(range(n + 1))
    size = [1] * (n + 1)

    def find(v):
        while parent[v] != v:
            parent[v] = parent[parent[v]]
            v = parent[v]
        return v

    out = []
    for line in lines[1:1 + q]:
        parts = line.split()
        if not parts:
            continue
        x, y = int(parts[1]), int(parts[2])
        if parts[0] == "UNION":
            rx, ry = find(x), find(y)
            if rx != ry:
                if size[rx] < size[ry]:
                    rx, ry = ry, rx
                parent[ry] = rx
                size[rx] += size[ry]
        else:  # ASK
            out.append("YES" if find(x) == find(y) else "NO")
    sys.stdout.write("\n".join(out))

main()
