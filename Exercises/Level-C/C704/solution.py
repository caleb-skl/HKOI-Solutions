import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    a = data[1:1 + n]
    total = 0
    stack = [(0, n - 1)]
    while stack:
        l, r = stack.pop()
        if l > r:
            continue
        total += r - l + 1
        if l < r:
            p = a[r]
            i = l
            for j in range(l, r):
                if a[j] <= p:
                    a[i], a[j] = a[j], a[i]
                    i += 1
            a[i], a[r] = a[r], a[i]
            stack.append((l, i - 1))
            stack.append((i + 1, r))
    print(" ".join(map(str, sorted(data[1:1 + n]))))
    print(total)

main()
