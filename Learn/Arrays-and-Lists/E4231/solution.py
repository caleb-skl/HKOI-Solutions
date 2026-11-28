n = int(input())
values = list(map(int, input().split()))
target = int(input())
first = -1
last = -1
for i in range(n):
    if values[i] == target:
        if first == -1:
            first = i + 1
        last = i + 1
print(first, last)
