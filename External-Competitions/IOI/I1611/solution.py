import sys

# IOI 2016 "Detecting Molecules" (HKOI version). Sort the molecules by
# weight. Because u - l >= w_max - w_min, whenever any subset has total
# weight in [l, u], some set of consecutive molecules in the sorted
# order does too; a two-pointer scan finds such a window.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, l, u = data[0], data[1], data[2]
    w = data[3:3 + n]
    order = sorted(range(n), key=lambda i: w[i])
    sw = [w[i] for i in order]
    ans = None
    left = 0
    cur = 0
    for right in range(n):
        cur += sw[right]
        while cur > u and left <= right:
            cur -= sw[left]
            left += 1
        if l <= cur <= u and right >= left:
            ans = order[left:right + 1]
            break
    if ans is None:
        print(0)
    else:
        print(len(ans))
        print(" ".join(map(str, ans)))

solve()
