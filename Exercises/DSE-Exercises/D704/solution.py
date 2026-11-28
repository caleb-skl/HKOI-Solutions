import sys
lines = [ln for ln in sys.stdin.read().splitlines() if ln.strip()]
N, H = map(int, lines[0].split())
values = [0] + list(map(int, lines[1].split()))
nxt = [0] + list(map(int, lines[2].split()))
x, y = map(int, lines[3].split())
order = []
cur = H
while cur != 0:
    order.append(cur)
    cur = nxt[cur]
new_index = N + 1
if y == 0:
    print(new_index)
    print(x, H)
    print(-1)
else:
    p = order[y - 1]
    print(H)
    print(x, nxt[p])
    print(p, values[p], new_index)
