import sys
from collections import defaultdict

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    nx, ny = data[0], data[1]
    vals = data[2:]
    xrows = [(vals[2 * i], vals[2 * i + 1]) for i in range(nx)]
    base = 2 * nx
    ymap = defaultdict(list)
    for j in range(ny):
        c, b = vals[base + 2 * j], vals[base + 2 * j + 1]
        ymap[b].append(c)
    out = []
    for a, b in xrows:
        matches = ymap.get(b)
        if matches:
            for c in matches:
                out.append(f"{a} {b} {c}")
        else:
            out.append(f"{a} {b} null")
    sys.stdout.write("\n".join(out))

main()
