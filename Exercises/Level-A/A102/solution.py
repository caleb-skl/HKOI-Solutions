import sys
from collections import defaultdict

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    idx = 2
    starts = defaultdict(list)   # x -> list of y of horizontals starting at x
    ends = defaultdict(list)     # x -> list of y of horizontals ending at x
    max_y = 0
    for _ in range(n):
        x1, x2, y = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        starts[x1].append(y)
        ends[x2].append(y)
        if y > max_y:
            max_y = y
    queries = defaultdict(list)  # x -> list of (y1, y2) of verticals at x
    for _ in range(m):
        x, y1, y2 = data[idx], data[idx + 1], data[idx + 2]
        idx += 3
        queries[x].append((y1, y2))
        if y2 > max_y:
            max_y = y2
    # Fenwick tree over y storing how many active horizontals sit at each y.
    bit = [0] * (max_y + 2)

    def bit_add(i, delta):
        while i < len(bit):
            bit[i] += delta
            i += i & -i

    def bit_sum(i):
        s = 0
        while i > 0:
            s += bit[i]
            i -= i & -i
        return s

    total = 0
    for x in sorted(set(starts) | set(ends) | set(queries)):
        for y in starts.get(x, ()):
            bit_add(y, 1)
        for y1, y2 in queries.get(x, ()):
            total += bit_sum(y2) - bit_sum(y1 - 1)
        for y in ends.get(x, ()):
            bit_add(y, -1)
    print(total)

main()
