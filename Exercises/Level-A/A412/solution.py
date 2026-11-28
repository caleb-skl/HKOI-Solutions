import sys
from collections import deque
sys.setrecursionlimit(100000)

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    K, N = data[0], data[1]
    A = data[2:2 + K]
    idx = 2 + K
    question_cats = []
    for _ in range(N):
        p = data[idx]
        idx += 1
        cats = data[idx:idx + p]
        idx += p
        question_cats.append(cats)
    M = sum(A)
    # Flow network: source -> category i (cap A_i); category i -> question q
    # (cap 1) when q belongs to i; question q -> sink (cap 1).
    SRC = 0
    cat0 = 1
    q0 = 1 + K
    SNK = 1 + K + N
    graph = [[] for _ in range(SNK + 1)]

    def add_edge(u, v, c):
        graph[u].append([v, c, len(graph[v])])
        graph[v].append([u, 0, len(graph[u]) - 1])
        return graph[u][-1]

    for i in range(K):
        add_edge(SRC, cat0 + i, A[i])
    cat_edges = []  # cat_edges[i] = list of (question, edge_ref)
    for i in range(K):
        cat_edges.append([])
    for qi, cats in enumerate(question_cats):
        for c in cats:
            e = add_edge(cat0 + (c - 1), q0 + qi, 1)
            cat_edges[c - 1].append((qi + 1, e))
        add_edge(q0 + qi, SNK, 1)
    # Dinic
    flow = 0
    INF = 10 ** 18
    while True:
        level = [-1] * (SNK + 1)
        level[SRC] = 0
        dq = deque([SRC])
        while dq:
            v = dq.popleft()
            for to, cap, rev in graph[v]:
                if cap > 0 and level[to] == -1:
                    level[to] = level[v] + 1
                    dq.append(to)
        if level[SNK] == -1:
            break
        it = [0] * (SNK + 1)

        def dfs(v, f):
            if v == SNK:
                return f
            for i in range(it[v], len(graph[v])):
                it[v] = i
                to, cap, rev = graph[v][i]
                if cap > 0 and level[to] == level[v] + 1:
                    pushed = dfs(to, min(f, cap))
                    if pushed:
                        graph[v][i][1] -= pushed
                        graph[to][rev][1] += pushed
                        return pushed
            return 0

        while True:
            pushed = dfs(SRC, INF)
            if not pushed:
                break
            flow += pushed
    if flow < M:
        print("No Solution!")
        return
    out = []
    for i in range(K):
        chosen = [str(q) for q, e in cat_edges[i] if e[1] == 0]
        out.append(f"{i + 1}: " + " ".join(chosen))
    sys.stdout.write("\n".join(out))

main()
