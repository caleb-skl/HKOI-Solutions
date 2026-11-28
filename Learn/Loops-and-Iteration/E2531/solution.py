H, W = map(int, input().split())
for r in range(H):
    print(" ".join(str(r + c) for c in range(W)))
