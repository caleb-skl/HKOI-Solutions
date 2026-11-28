import sys
lines = [ln for ln in sys.stdin.read().splitlines() if ln.strip()]
N, H = map(int, lines[0].split())
values = [0] + list(map(int, lines[1].split()))
nxt = [0] + list(map(int, lines[2].split()))
y = int(lines[3].split()[0])
order = []
cur = H
while cur != 0:
    order.append(cur)
    cur = nxt[cur]
if y == 1:
    print(nxt[H])
    print(-1)
else:
    p = order[y - 2]
    d = order[y - 1]
    print(H)
    print(p, values[p], nxt[d])
