n = int(input())
a = list(map(int, input().split()))
K = int(input())
print(*(a[K:] + a[:K]))
