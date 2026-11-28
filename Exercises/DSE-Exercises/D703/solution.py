import sys
data = list(map(int, sys.stdin.read().split()))
N, H = data[0], data[1]
values = data[2:2 + N]
nxt = data[2 + N:2 + 2 * N]
out = []
cur = H
steps = 0
while cur != 0 and steps <= N:
    out.append(str(values[cur - 1]))
    cur = nxt[cur - 1]
    steps += 1
out.append("End")
print("\n".join(out))
