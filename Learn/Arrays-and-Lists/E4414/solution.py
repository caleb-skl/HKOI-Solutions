n = int(input())
tokens = input().split()
seen = [False] * 100
has_duplicate = False
for i in range(n):
    val = int(tokens[i])
    if seen[val]:
        has_duplicate = True
    seen[val] = True
if has_duplicate:
    print("YES")
else:
    print("NO")
