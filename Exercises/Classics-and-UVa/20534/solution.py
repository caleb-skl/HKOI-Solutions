import sys
import math

def minimax(pts):
    n = len(pts)
    # Prim's MST from node 0, then the max edge on the tree path 0 -> 1,
    # or direct minimax Dijkstra (same result); use modified Dijkstra.
    INF = float("inf")
    best = [INF] * n
    best[0] = 0.0
    done = [False] * n
    parent = [-1] * n
    for _ in range(n):
        u = -1
        for i in range(n):
            if not done[i] and (u == -1 or best[i] < best[u]):
                u = i
        if u == -1:
            break
        done[u] = True
        if u == 1:
            break
        x1, y1 = pts[u]
        for v in range(n):
            if not done[v]:
                x2, y2 = pts[v]
                d = math.hypot(x1 - x2, y1 - y2)
                cand = max(best[u], d)
                if cand < best[v]:
                    best[v] = cand
    return best[1]

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        n = data[i]
        if n == 0:
            break
        i += 1
        pts = []
        for _ in range(n):
            pts.append((data[i], data[i + 1]))
            i += 2
        out.append(f"{minimax(pts):.3f}")
    sys.stdout.write("\n".join(out))

main()
