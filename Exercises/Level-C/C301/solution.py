import sys

def main():
    data = sys.stdin.read().split()
    n, k = int(data[0]), int(data[1])
    if k == n - 1:
        print(-1)
        return
    a = list(range(1, n + 1))
    rest = a[k:]  # positions k+1 .. n (0-based k .. n-1), to be deranged
    if len(rest) >= 2:
        rotated = rest[1:] + rest[:1]
        a[k:] = rotated
    print(" ".join(map(str, a)))

main()
