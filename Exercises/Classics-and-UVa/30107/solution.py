import sys
import heapq

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    low = []   # max-heap (negated): the smaller half, size (n+1)//2
    high = []  # min-heap: the larger half
    out = []
    for x in data:
        heapq.heappush(low, -x)
        heapq.heappush(high, -heapq.heappop(low))
        if len(low) < len(high):
            heapq.heappush(low, -heapq.heappop(high))
        n = len(low) + len(high)
        if n % 2 == 1:
            med = -low[0]
        else:
            med = (-low[0] + high[0]) // 2
        out.append(str(med))
    sys.stdout.write("\n".join(out))

main()
