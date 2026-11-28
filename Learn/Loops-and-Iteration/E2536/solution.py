H, W = map(int, input().split())
for r in range(H):
    print("".join("#" if (r + c) % 2 == 0 else "." for c in range(W)))
