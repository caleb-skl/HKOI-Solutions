import sys
from bisect import bisect_left

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    n, k = data[0], data[1]
    arr = data[2:2 + n]
    i = bisect_left(arr, k)
    candidates = []
    if i < n:
        candidates.append(arr[i])
    if i > 0:
        candidates.append(arr[i - 1])
    # Smallest distance; on a tie, the larger number.
    best = max(candidates, key=lambda m: (-abs(m - k), m))
    print(best)

main()
