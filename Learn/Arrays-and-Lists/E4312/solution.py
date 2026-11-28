n = int(input())
values = list(map(int, input().split()))
p = int(input())
for i in range(p - 1, n - 1):
    values[i] = values[i + 1]
n = n - 1
for index in range(n):
    if index > 0:
        print(" ", end="")
    print(values[index], end="")
print()
