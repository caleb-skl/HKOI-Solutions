N = int(input())
count = 0
for d in range(1, N + 1):
    if N % d == 0:
        count += 1
print(count)
