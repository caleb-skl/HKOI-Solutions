import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    edges = []
    idx = 2
    for _ in range(m):
        edges.append((data[idx], data[idx + 1], data[idx + 2]))
        idx += 3
    INF = 10 ** 9
    dist = [INF] * (n + 1)
    dist[1] = 0
    for _ in range(n - 1):
        changed = False
        for u, v, w in edges:
            if dist[u] != INF and dist[u] + w < dist[v]:
                dist[v] = dist[u] + w
                changed = True
        if not changed:
            break
    has_cycle = False
    for u, v, w in edges:
        if dist[u] != INF and dist[u] + w < dist[v]:
            has_cycle = True
            break
    if has_cycle:
        print("Yes")
        print(" ".join(["0"] * n))
    else:
        print("No")
        print(" ".join(str(dist[i]) for i in range(1, n + 1)))

main()
