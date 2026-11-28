import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    i = 1
    out = []
    for _ in range(n):
        if i >= len(data):
            break
        f = data[i]
        i += 1
        total = 0
        for _ in range(f):
            size, animals, friend = data[i], data[i + 1], data[i + 2]
            i += 3
            total += size * friend
        out.append(str(total))
    sys.stdout.write("\n".join(out))

main()
