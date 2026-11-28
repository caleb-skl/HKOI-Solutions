n = int(input())
values = list(map(int, input().split()))
parts = []
for value in values:
    parts.append(str(value))
joined = " ".join(parts)
print(joined)
