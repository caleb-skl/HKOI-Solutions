import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, m, k = data[0], data[1], data[2]

    def ok(s):
        return (s // n) * (s // m) >= k

    lo, hi = 0, 1
    while not ok(hi):
        hi *= 2
    while lo + 1 < hi:
        mid = (lo + hi) // 2
        if ok(mid):
            hi = mid
        else:
            lo = mid
    print(hi)

main()
