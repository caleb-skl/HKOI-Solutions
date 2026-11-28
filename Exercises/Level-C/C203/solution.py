import sys
from bisect import bisect_left

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, q = data[0], data[1]
    a = data[2:2 + n]
    vals = sorted(set(a))
    out = []
    for x in data[2 + n:2 + n + q]:
        out.append(str(bisect_left(vals, x) + 1))
    sys.stdout.write("\n".join(out))

main()
