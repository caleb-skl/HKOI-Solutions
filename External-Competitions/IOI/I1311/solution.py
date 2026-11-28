import sys
sys.setrecursionlimit(1 << 25)

# IOI 2013 "Dreaming" (HKOI version). The given trails form a
# forest. New trails all have length L and may join any two
# billabongs in different components. Joining the components at
# their centres (a node minimising the eccentricity) in a star-like
# fashion is optimal: with component radii sorted decreasingly
# r1 >= r2 >= r3, the answer is
#   max( largest diameter, r1 + r2 + L, r2 + r3 + 2L )
# (terms needing more components are dropped).

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); m = next(it); L = next(it)
    adj = [[] for _ in range(n)]
    for _ in range(m):
        a = next(it); b = next(it); t = next(it)
        adj[a].append((b, t))
        adj[b].append((a, t))
    if n == 1:
        print(0)
        return
    seen = [False] * n
    diams = []
    radii = []
    for start in range(n):
        if seen[start]:
            continue
        # collect the component
        comp = []
        stack = [start]
        seen[start] = True
        while stack:
            u = stack.pop()
            comp.append(u)
            for v, _ in adj[u]:
                if not seen[v]:
                    seen[v] = True
                    stack.append(v)
        def farthest(src):
            dist = {src: 0}
            stack = [src]
            far = src
            while stack:
                u = stack.pop()
                for v, w in adj[u]:
                    if v not in dist:
                        dist[v] = dist[u] + w
                        stack.append(v)
                        if dist[v] > dist[far]:
                            far = v
            return far, dist
        a, _ = farthest(comp[0])
        b, dista = farthest(a)
        _, distb = farthest(b)
        diams.append(dista[b])
        radii.append(min(max(dista[v], distb[v]) for v in comp))
    radii.sort(reverse=True)
    ans = max(diams)
    if len(radii) >= 2:
        ans = max(ans, radii[0] + radii[1] + L)
    if len(radii) >= 3:
        ans = max(ans, radii[1] + radii[2] + 2 * L)
    print(ans)

solve()
