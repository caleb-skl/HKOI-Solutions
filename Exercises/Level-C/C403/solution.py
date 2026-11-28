import sys

def main():
    data = sys.stdin.read().split()
    n, t = int(data[0]), int(data[1])
    xs = list(map(int, data[2:2 + n]))
    d = data[2 + n]
    final = [x + t if d[i] == "R" else x - t for i, x in enumerate(xs)]
    final.sort()
    print(" ".join(map(str, final)))

main()
