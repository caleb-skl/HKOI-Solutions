import sys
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
    idx = 3
    for _ in range(k):
        u, v = data[idx] - 1, data[idx + 1] - 1
        idx += 2
        adj[u].append(v)
    matching, _, _ = hopcroft_karp(adj, n, m)
    print(matching)

main()
