import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    a = data[2:2 + n]
    b = data[2 + n:2 + n + m]
    out = []
    i = j = 0
    while i < n and j < m:
        if a[i] <= b[j]:
            out.append(str(a[i])); i += 1
        else:
            out.append(str(b[j])); j += 1
    out.extend(map(str, a[i:]))
    out.extend(map(str, b[j:]))
    sys.stdout.write(" ".join(out))

main()
