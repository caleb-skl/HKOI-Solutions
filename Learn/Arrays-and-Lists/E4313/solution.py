n = int(input())
values = list(map(int, input().split()))
p = int(input())
x = int(input())
values.append(0)
for i in range(n, p - 1, -1):
    values[i] = values[i - 1]
values[p - 1] = x
n = n + 1
for index in range(n):
    if index > 0:
        print(" ", end="")
    print(values[index], end="")
print()
