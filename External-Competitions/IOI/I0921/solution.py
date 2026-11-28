# IOI 2009 "Garage" (HKOI version).
# Direct simulation: free spaces in a min-heap by number,
# waiting cars in a FIFO queue. A departing car frees its
# space, which immediately goes to the first waiting car.

import sys
import heapq
from collections import deque

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n, m = data[0], data[1]
    rate = data[2:2 + n]
    weight = data[2 + n:2 + n + m]
    events = data[2 + n + m:2 + n + m + 2 * m]
    free = list(range(n))
    heapq.heapify(free)
    queue = deque()
    space_of = [None] * (m + 1)
    total = 0
    def park(car, space):
        nonlocal total
        space_of[car] = space
        total += weight[car - 1] * rate[space]
    for e in events:
        if e > 0:
            if free:
                park(e, heapq.heappop(free))
            else:
                queue.append(e)
        else:
            car = -e
            sp = space_of[car]
            space_of[car] = None
            if queue:
                park(queue.popleft(), sp)
            else:
                heapq.heappush(free, sp)
    print(total)

solve()
