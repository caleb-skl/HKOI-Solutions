import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    for i in range(0, len(data) - 2, 3):
        b, p, m = data[i], data[i + 1], data[i + 2]
        out.append(str(pow(b, p, m)))
    sys.stdout.write("\n".join(out))

main()
