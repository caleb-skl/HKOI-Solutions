n = int(input())
a = list(map(int, input().split()))
P, Q = map(int, input().split())
a[P - 1], a[Q - 1] = a[Q - 1], a[P - 1]
print(*a)
