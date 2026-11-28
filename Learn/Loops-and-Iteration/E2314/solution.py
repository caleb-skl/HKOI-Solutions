N = int(input())
largest = int(input())
for i in range(N - 1):
    x = int(input())
    if x > largest:
        largest = x
print(largest)
