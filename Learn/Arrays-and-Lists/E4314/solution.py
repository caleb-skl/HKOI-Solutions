n = int(input())
a = list(map(int, input().split()))
q = int(input())
for _ in range(q):
    P, X = map(int, input().split())
    a[P - 1] = X
print(*a)
