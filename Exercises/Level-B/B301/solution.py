import sys
import heapq

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, k = data[0], data[1]
    h = data[2:2 + n]
    if n == 1:
        print(0)
        return
    INF = float("inf")
    # Coordinate-compress heights; a segment tree over height ranks stores,
    # for the buildings currently inside the sliding window, the minimum of
    # dp[i] - h[i] and of dp[i] + h[i] per rank.
    ranks = {v: r for r, v in enumerate(sorted(set(h)))}
    R = len(ranks)
    size = 1
    while size < R:
        size *= 2
    seg_minus = [INF] * (2 * size)
    seg_plus = [INF] * (2 * size)
    # Per-rank lazy multisets (min-heap + removal heap) for the two values.
    minus_heap = {}
    plus_heap = {}
    minus_del = {}
    plus_del = {}

    def clean(heap, dele):
        while heap and dele and heap[0] == dele[0]:
            heapq.heappop(heap)
            heapq.heappop(dele)

    def refresh(r):
        mh = minus_heap.get(r)
        ph = plus_heap.get(r)
        if mh:
            clean(mh, minus_del.get(r, []))
        if ph:
            clean(ph, plus_del.get(r, []))
        seg_minus[size + r] = mh[0] if mh else INF
        seg_plus[size + r] = ph[0] if ph else INF
        p = (size + r) // 2
        while p:
            left = 2 * p
            seg_minus[p] = seg_minus[left] if seg_minus[left] < seg_minus[left + 1] else seg_minus[left + 1]
            seg_plus[p] = seg_plus[left] if seg_plus[left] < seg_plus[left + 1] else seg_plus[left + 1]
            p //= 2

    def add(i, dp_i):
        r = ranks[h[i]]
        heapq.heappush(minus_heap.setdefault(r, []), dp_i - h[i])
        heapq.heappush(plus_heap.setdefault(r, []), dp_i + h[i])
        refresh(r)

    def remove(i, dp_i):
        r = ranks[h[i]]
        heapq.heappush(minus_del.setdefault(r, []), dp_i - h[i])
        heapq.heappush(plus_del.setdefault(r, []), dp_i + h[i])
        refresh(r)

    def range_min(seg, l, r):  # inclusive rank range
        l += size
        r += size
        res = INF
        while l <= r:
            if l % 2 == 1:
                if seg[l] < res:
                    res = seg[l]
                l += 1
            if r % 2 == 0:
                if seg[r] < res:
                    res = seg[r]
                r -= 1
            l //= 2
            r //= 2
        return res

    dp = [INF] * n
    dp[0] = 0
    add(0, 0)
    for j in range(1, n):
        if j - k - 1 >= 0:
            remove(j - k - 1, dp[j - k - 1])
        r = ranks[h[j]]
        best = range_min(seg_minus, 0, r) + h[j]        # window i with h[i] <= h[j]
        cand = range_min(seg_plus, r, R - 1) - h[j]     # window i with h[i] >= h[j]
        if cand < best:
            best = cand
        dp[j] = best
        add(j, dp[j])
    print(dp[n - 1])

main()
