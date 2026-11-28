n = int(input())
k = int(input())
for x in range(1, n + 1):
    if x % k == 0:
        print(x)
