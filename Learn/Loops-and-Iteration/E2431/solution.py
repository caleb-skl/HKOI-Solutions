N, D = map(int, input().split())
count = 0
while N >= D:
    N -= D
    count += 1
print(count)
print(N)
