n, k = map(int, input().split())
total = 0
for value in range(1, n + 1):
    remaining = value
    digit_sum = 0
    while remaining > 0:
        digit_sum += remaining % 10
        remaining //= 10
    if digit_sum == k:
        continue
    total += value * value
print(total)
