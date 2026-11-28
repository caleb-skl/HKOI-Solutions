a, b, k = map(int, input().split())
for value in range(a, b + 1):
    remaining = value
    digit_sum = 0
    while remaining > 0:
        digit_sum += remaining % 10
        remaining //= 10
    if digit_sum == k:
        print(value)
        break
else:
    print("None")
