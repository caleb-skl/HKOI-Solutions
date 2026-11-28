import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    a = data[1:1 + n]
    out = []
    place = 1
    for _ in range(4):
        a = sorted(a, key=lambda v: (v // place) % 10)  # sorted() is stable
        out.append(" ".join(map(str, a)))
        place *= 10
    print("\n".join(out))

main()
