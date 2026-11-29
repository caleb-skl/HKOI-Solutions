# NOI 2015 "荷馬史詩" (Homer's Epic).
# A prefix-free k-ary code of minimum weighted length
# is a k-ary Huffman code. Pad with dummy zero-weight
# words so the tree is full ((count - 1) divisible by
# k - 1). Merge order (weight, height): among equal
# weights the shallower subtree merges first, which
# keeps the longest codeword as short as possible
# among all minimum-cost codes. Line 1 is the minimum
# total length; line 2 is that longest codeword.

import sys
from heapq import heappush, heappop

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, k = data[0], data[1]
    w = data[2:2 + n]
    if n == 1:
        print(0)
        print(0)
        return
    heap = []
    uid = 0
    for x in w:
        heappush(heap, (x, 0, uid))
        uid += 1
    dummies = (k - 1 - (n - 1) % (k - 1)) % (k - 1)
    for _ in range(dummies):
        heappush(heap, (0, 0, uid))
        uid += 1
    total = 0
    while len(heap) > 1:
        s = 0
        h = 0
        for _ in range(k):
            x, hh, _ = heappop(heap)
            s += x
            h = max(h, hh)
        total += s
        heappush(heap, (s, h + 1, uid))
        uid += 1
    print(total)
    print(heap[0][1])

solve()
