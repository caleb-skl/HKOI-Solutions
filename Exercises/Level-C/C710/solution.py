import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    a = data[1:1 + n]
    counts = [0] * 101
    for v in a:
        counts[v] += 1
    print(" ".join(map(str, counts[1:])))
    out = []
    for v in range(1, 101):
        out.extend([str(v)] * counts[v])
    print(" ".join(out))

main()
