N = int(input())
count = 0
prev = None
for i in range(N):
    x = int(input())
    if prev is not None and x > prev:
        count += 1
    prev = x
print(count)
