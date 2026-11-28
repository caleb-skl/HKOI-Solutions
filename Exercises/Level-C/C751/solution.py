import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, k = data[0], data[1]
    a = data[2:2 + n]
    if sum(a) < k:
        print(0)
        return

    def pieces(x):
        total = 0
        for v in a:
            total += v // x
            if total >= k:  # early stop: only need to know >= k
                break
        return total

    lo, hi = 1, max(a)  # pieces(lo) >= k is guaranteed by the sum check
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if pieces(mid) >= k:
            lo = mid
        else:
            hi = mid - 1
    print(lo)

main()
