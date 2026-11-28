vals = list(map(int, input().split()))
H = vals[0]
W = vals[1] if len(vals) > 1 else vals[0]
for r in range(1, H + 1):
    print(str(r) * W)
