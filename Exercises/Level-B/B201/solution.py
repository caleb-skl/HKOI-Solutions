import sys
from collections import deque

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    k = data[2]
    dist = [-1] * (n * m)
    dq = deque()
    idx = 3
    for _ in range(k):
        x, y = data[idx] - 1, data[idx + 1] - 1
        idx += 2
        cell = x * m + y
        if dist[cell] != 0:
            dist[cell] = 0
            dq.append(cell)
    while dq:
        cell = dq.popleft()
        x, y = divmod(cell, m)
        d = dist[cell] + 1
        if x > 0 and dist[cell - m] == -1:
            dist[cell - m] = d
            dq.append(cell - m)
        if x + 1 < n and dist[cell + m] == -1:
            dist[cell + m] = d
            dq.append(cell + m)
        if y > 0 and dist[cell - 1] == -1:
            dist[cell - 1] = d
            dq.append(cell - 1)
        if y + 1 < m and dist[cell + 1] == -1:
            dist[cell + 1] = d
            dq.append(cell + 1)
    out = []
    for i in range(n):
        out.append(" ".join(map(str, dist[i * m:(i + 1) * m])))
    sys.stdout.write("\n".join(out))

main()
