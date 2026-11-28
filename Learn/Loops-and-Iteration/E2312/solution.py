N = int(input())
L, R = map(int, input().split())
count = 0
for i in range(N):
    x = int(input())
    if L <= x <= R:
        count += 1
print(count)
