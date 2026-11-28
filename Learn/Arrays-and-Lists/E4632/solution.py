N = int(input())
values = list(map(int, input().split()))
i = int(input())
new_value = int(input())
values[i] = new_value
max_value = values[0]
for value in values:
    if value > max_value:
        max_value = value
print(max_value)
print(' '.join(map(str, values)))
