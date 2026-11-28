import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    rects = []
    for i in range(n):
        x1, y1, x2, y2 = data[1 + 4 * i:1 + 4 * i + 4]
        rects.append((min(x1, x2), max(x1, x2), min(y1, y2), max(y1, y2)))
    edges = []
    for i in range(n):
        ax0, ax1, ay0, ay1 = rects[i]
        for j in range(i + 1, n):
            bx0, bx1, by0, by1 = rects[j]
            x_ov = min(ax1, bx1) - max(ax0, bx0)
            y_ov = min(ay1, by1) - max(ay0, by0)
            x_gap = max(ax0 - bx1, bx0 - ax1, 0)
            y_gap = max(ay0 - by1, by0 - ay1, 0)
            best = None
            if y_ov >= 1:
                best = x_gap
            if x_ov >= 1:
                best = y_gap if best is None else min(best, y_gap)
            if best is not None:
                edges.append((best, i, j))
    edges.sort()
    parent = list(range(n))

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    total = 0
    used = 0
    for w, i, j in edges:
        ri, rj = find(i), find(j)
        if ri != rj:
            parent[ri] = rj
            total += w
            used += 1
    if used != n - 1:
        print("FAIL")
    else:
        print(total)

main()
