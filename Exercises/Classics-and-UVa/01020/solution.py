import sys
from collections import Counter

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    nx, ny = data[0], data[1]
    vals = data[2:]
    cx = Counter()
    for i in range(nx):
        cx[vals[2 * i + 1]] += 1
    total = 0
    base = 2 * nx
    for j in range(ny):
        total += cx.get(vals[base + 2 * j + 1], 0)
    print(total)

main()
