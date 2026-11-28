import sys
import heapq

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    apps = []
    for i in range(n):
        s = data[1 + 2 * i]
        e = data[2 + 2 * i]
        if e <= s:
            e = s + e  # sample format: second value is the length of availability
        if e - s >= 480:
            apps.append((s, e))
    apps.sort()
    heap = []  # max-heap by end time (negated for min-heap)
    idx = 0
    reach = 0
    hired = 0
    while reach < 1440:
        while idx < len(apps) and apps[idx][0] <= reach:
            heapq.heappush(heap, -apps[idx][1])
            idx += 1
        # discard candidates that cannot extend the reach
        while heap and -heap[0] <= reach:
            heapq.heappop(heap)
        if not heap:
            print(-1)
            return
        reach = -heapq.heappop(heap)
        hired += 1
    print(hired)

main()
