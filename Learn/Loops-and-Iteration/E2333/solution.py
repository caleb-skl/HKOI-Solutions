N = int(input())
mx = None
mn = None
for i in range(N):
    x = int(input())
    mx = x if mx is None else max(mx, x)
    mn = x if mn is None else min(mn, x)
    print(mx - mn)
