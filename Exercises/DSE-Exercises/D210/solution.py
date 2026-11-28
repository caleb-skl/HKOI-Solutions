N = int(input())
pts = [tuple(map(int, input().split())) for _ in range(N)]
s = 0
for i in range(N):
    x1, y1 = pts[i]
    x2, y2 = pts[(i + 1) % N]
    s += x1 * y2 - x2 * y1
print(f"{abs(s) / 2:.1f}")
