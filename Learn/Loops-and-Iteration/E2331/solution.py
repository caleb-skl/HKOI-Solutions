n = int(input())
minimum = int(input())
for i in range(1, n):
    value = int(input())
    if value < minimum:
        minimum = value
print(minimum)
