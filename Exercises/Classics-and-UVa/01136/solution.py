import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    intervals = []
    for i in range(n):
        intervals.append((data[1 + 2 * i + 1], data[1 + 2 * i]))  # (F, S)
    intervals.sort()
    count = 0
    placed = None
    for f, s in intervals:
        if placed is None or placed < s:
            count += 1
            placed = f
    print(count)

main()
