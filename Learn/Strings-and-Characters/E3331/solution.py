digits = input()
total = 0
for i, ch in enumerate(digits):
    total += (i + 1) * int(ch)
print(total)
