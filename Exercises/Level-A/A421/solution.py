import sys
from collections import deque
sys.setrecursionlimit(1 << 25)

def hopcroft_karp(adj, n_left, n_right):
    """adj[u] = list of right vertices (0-based) adjacent to left u.
    Returns (matching size, match_l, match_r)."""
    from collections import deque
    INF = float("inf")
    match_l = [-1] * n_left
    match_r = [-1] * n_right
    dist = [0] * n_left

    def bfs():
        dq = deque()
        for u in range(n_left):
            if match_l[u] == -1:
                dist[u] = 0
                dq.append(u)
            else:
                dist[u] = INF
        found = False
        while dq:
            u = dq.popleft()
            for v in adj[u]:
                w = match_r[v]
                if w != -1 and dist[w] == INF:
                    dist[w] = dist[u] + 1
                    dq.append(w)
                if w == -1:
                    found = True
        return found

    def dfs(u):
        for v in adj[u]:
            w = match_r[v]
            if w == -1 or (dist[w] == dist[u] + 1 and dfs(w)):
                match_l[u] = v
                match_r[v] = u
                return True
        dist[u] = float("inf")
        return False

    matching = 0
    while bfs():
        for u in range(n_left):
            if match_l[u] == -1 and dfs(u):
                matching += 1
    return matching, match_l, match_r

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m, k = data[0], data[1], data[2]
    adj = [[] for _ in range(n)]
    edges = []
    idx = 3
    for _ in range(k):
        u, v = data[idx] - 1, data[idx + 1] - 1 - n
        idx += 2
        adj[u].append(v)
        edges.append((u, v))
    matching, match_l, match_r = hopcroft_karp(adj, n, m)
    # König's theorem: let Z be the set of vertices reachable from some
    # unmatched left vertex by an alternating path (non-matching edges from
    # L to R, matching edges from R to L). Then C = (L \ Z) ∪ (R ∩ Z) is a
    # minimum vertex cover, and its complement is a maximum independent set.
    in_z_l = [False] * n
    in_z_r = [False] * m
    dq = deque()
    for u in range(n):
        if match_l[u] == -1:
            in_z_l[u] = True
            dq.append(("L", u))
    while dq:
        side, x = dq.popleft()
        if side == "L":
            for v in adj[x]:
                if match_l[x] != v and not in_z_r[v]:
                    in_z_r[v] = True
                    dq.append(("R", v))
        else:
            w = match_r[x]
            if w != -1 and not in_z_l[w]:
                in_z_l[w] = True
                dq.append(("L", w))
    cover = [u + 1 for u in range(n) if not in_z_l[u]]
    cover += [n + v + 1 for v in range(m) if in_z_r[v]]
    in_cover = [False] * (n + m)
    for vtx in cover:
        in_cover[vtx - 1] = True
    indep = [vtx + 1 for vtx in range(n + m) if not in_cover[vtx]]
    out = [str(len(cover)), " ".join(map(str, cover)),
           str(len(indep)), " ".join(map(str, indep))]
    sys.stdout.write("\n".join(out))

main()
