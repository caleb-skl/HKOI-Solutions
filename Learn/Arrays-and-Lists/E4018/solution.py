n = int(input())
values = list(map(int, input().split()))
index = n - 1
while index >= 0:
    print(values[index])
    index = index - 1
