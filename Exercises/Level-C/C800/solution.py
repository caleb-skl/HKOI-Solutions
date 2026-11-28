import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    adj = [[] for _ in range(n + 1)]
    idx = 2
    for _ in range(m):
        x, y = data[idx], data[idx + 1]
        idx += 2
        adj[x].append(y)
        adj[y].append(x)
    for v in range(1, n + 1):
        adj[v].sort()
    visited = [False] * (n + 1)
    order = []
    # Iterative DFS that exactly mimics the recursive algorithm:
    # each stack frame holds the vertex and the next neighbour index to try.
    visited[1] = True
    order.append(1)
    stack = [(1, 0)]
    while stack:
        v, i = stack[-1]
        if i < len(adj[v]):
            stack[-1] = (v, i + 1)
            w = adj[v][i]
            if not visited[w]:
                visited[w] = True
                order.append(w)
                stack.append((w, 0))
        else:
            stack.pop()
    sys.stdout.write("\n".join(map(str, order)))

main()
