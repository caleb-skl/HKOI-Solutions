n = int(input())
values = [0] * n
values[n - 1] = 1
for index in range(n):
    if index > 0:
        print(" ", end="")
    print(values[index], end="")
print()
