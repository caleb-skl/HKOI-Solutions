import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    vals = list(map(int, data[1:]))
    pairs = [(vals[i], vals[i + 1]) for i in range(0, 2 * n, 2)]
    pairs.sort(key=lambda p: p[0] * p[0] + p[1] * p[1])
    sys.stdout.write("\n".join(f"{x} {y}" for x, y in pairs))

main()
