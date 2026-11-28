n = int(input())
a = list(map(int, input().split()))
T, X = map(int, input().split())
print(*[X if v == T else v for v in a])
