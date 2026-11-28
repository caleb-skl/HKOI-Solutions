n = int(input())
a = list(map(int, input().split()))
seen = []
for v in a:
    if v not in seen:
        seen.append(v)
print(*seen)
