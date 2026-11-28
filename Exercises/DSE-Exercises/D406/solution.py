import sys
data = list(map(int, sys.stdin.read().split()))
N = data[0]
a = data[1:1 + N]
seen = set()
out = []
for x in a:
    if x not in seen:
        seen.add(x)
        out.append(x)
print(len(out))
print(*out)
