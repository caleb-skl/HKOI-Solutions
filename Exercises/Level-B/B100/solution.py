import sys
import heapq

def main():
    lines = sys.stdin.read().split("\n")
    if not lines or not lines[0].strip():
        return
    q = int(lines[0].split()[0])
    heap = []  # negated values -> max-heap
    out = []
    for line in lines[1:1 + q]:
        parts = line.split()
        if not parts:
            continue
        op = parts[0]
        if op == "PUSH":
            heapq.heappush(heap, -int(parts[1]))
        elif op == "POP":
            if heap:
                heapq.heappop(heap)
        elif op == "TOP":
            out.append(str(-heap[0]) if heap else "-1")
        elif op == "SIZE":
            out.append(str(len(heap)))
    sys.stdout.write("\n".join(out))

main()
