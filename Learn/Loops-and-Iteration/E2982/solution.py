N = int(input())
pts = [tuple(map(int, input().split())) for _ in range(N)]
total = 0
for i in range(N - 1):
    x1, y1 = pts[i]
    x2, y2 = pts[i + 1]
    total += x1 * y2 - y1 * x2
print(total)
