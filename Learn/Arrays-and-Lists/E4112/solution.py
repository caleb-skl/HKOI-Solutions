n = int(input())
a = list(map(int, input().split()))
L, R = map(int, input().split())
seg = a[L - 1:R]
print(min(seg))
print(max(seg))
