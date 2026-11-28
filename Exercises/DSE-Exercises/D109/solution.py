l1, r1 = map(int, input().split())
l2, r2 = map(int, input().split())
length = min(r1, r2) - max(l1, l2)
print(length if length >= 0 else "Not intersect")
