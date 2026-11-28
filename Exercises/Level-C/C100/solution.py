import sys

def main():
    n = int(sys.stdin.read().split()[0])
    out = []
    for d in (1000, 500, 100, 50, 20, 10):
        while n >= d:
            out.append(str(d))
            n -= d
    sys.stdout.write("\n".join(out))

main()
