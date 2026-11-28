import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 5:
        return
    mx, my, h, x, y = data[:5]
    heights = data[5:5 + mx * my]
    sx, sy = x - 1, y - 1  # x is the column, y is the row, both 1-based
    reached = bytearray(mx * my)
    start = sy * mx + sx
    reached[start] = 1
    queue = deque([start])
    while queue:
        cur = queue.popleft()
        cx, cy = cur % mx, cur // mx
        hc = heights[cur]
        for nx, ny in ((cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
            if 0 <= nx < mx and 0 <= ny < my:
                ni = ny * mx + nx
                if not reached[ni] and abs(heights[ni] - hc) <= h:
                    reached[ni] = 1
                    queue.append(ni)
    out = []
    for r in range(my):
        out.append("".join("1" if reached[r * mx + c] else "0" for c in range(mx)))
    sys.stdout.write("\n".join(out))

main()
