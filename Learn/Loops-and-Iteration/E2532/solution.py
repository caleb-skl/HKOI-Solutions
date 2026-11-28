def tri(t):
    # number of pairs (x, y) of non-negative integers with x + y <= t
    return 0 if t < 0 else (t + 1) * (t + 2) // 2

H, W, K = map(int, input().split())
T = K - 1  # count pairs with r + c <= T, 0 <= r < H, 0 <= c < W
ans = tri(T) - tri(T - H) - tri(T - W) + tri(T - H - W)
print(ans)
