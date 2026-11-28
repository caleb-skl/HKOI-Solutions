H, W = map(int, input().split())
for r in range(1, H + 1):
    print(" ".join(str(r * c) for c in range(1, W + 1)))
