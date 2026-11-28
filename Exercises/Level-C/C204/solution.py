import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, w = data[0], data[1]
    a = data[2:2 + n]
    best = 0
    left = 0
    s = 0
    for right in range(n):
        s += a[right]
        while s > w and left <= right:
            s -= a[left]
            left += 1
        if s <= w:
            best = max(best, right - left + 1)
    print(best)

main()
