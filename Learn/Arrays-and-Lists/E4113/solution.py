n = int(input())
a = list(map(int, input().split()))
q = int(input())
for _ in range(q):
    p = int(input())
    print(a[p - 1])
