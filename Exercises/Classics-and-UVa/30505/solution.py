import sys
sys.setrecursionlimit(10000)

def solve_one(n, enemies):
    adj = [set() for _ in range(n)]
    for i in range(n):
        for e in enemies[i]:
            if e != i:
                adj[i].add(e)
                adj[e].add(i)
    colour = [-1] * n
    total = 0
    for s in range(n):
        if colour[s] != -1:
            continue
        colour[s] = 0
        stack = [s]
        counts = [1, 0]
        bipartite = True
        while stack:
            u = stack.pop()
            for v in adj[u]:
                if colour[v] == -1:
                    colour[v] = colour[u] ^ 1
                    counts[colour[v]] += 1
                    stack.append(v)
                elif colour[v] == colour[u]:
                    bipartite = False
        if bipartite:
            total += max(counts)
    return total

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        n = data[i]
        i += 1
        enemies = []
        ok = True
        for person in range(n):
            if i >= len(data):
                ok = False
                break
            k = data[i]
            i += 1
            lst = data[i:i + k]
            i += k
            enemies.append({e - 1 for e in lst if 1 <= e <= n})
        if not ok:
            break
        out.append(str(solve_one(n, enemies)))
    sys.stdout.write("\n".join(out))

main()
