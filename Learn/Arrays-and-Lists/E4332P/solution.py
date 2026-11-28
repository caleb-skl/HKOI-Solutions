n = int(input())
values = list(map(int, input().split()))
p = int(input())
q = int(input())
del values[p - 1]
values.insert(q - 1, 99)
for index in range(len(values)):
    if index > 0:
        print(" ", end="")
    print(values[index], end="")
print()
