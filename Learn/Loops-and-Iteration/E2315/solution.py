n = int(input())
has_zero = False
for i in range(n):
    value = int(input())
    if value == 0:
        has_zero = True
print("Yes" if has_zero else "No")
