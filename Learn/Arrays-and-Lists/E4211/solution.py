n = int(input())
a = list(map(int, input().split()))
T = int(input())
print(a.index(T) + 1 if T in a else -1)
