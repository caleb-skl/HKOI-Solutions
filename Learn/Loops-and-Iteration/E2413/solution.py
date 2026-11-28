a, b, k = map(int, input().split())
value = a
steps = 0
while value < b:
    value += k
    steps += 1
print(steps)
print(value)
