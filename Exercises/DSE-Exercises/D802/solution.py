import sys
data = list(map(int, sys.stdin.read().split()))
N, order = data[0], data[1]
A = data[2:2 + N]
comp = {v: i + 1 for i, v in enumerate(sorted(set(A)))}
bit = [0] * (len(comp) + 2)
def bit_add(i, delta):
    while i < len(bit):
        bit[i] += delta
        i += i & -i
def bit_sum(i):
    s = 0
    while i > 0:
        s += bit[i]
        i -= i & -i
    return s
swaps = 0
for idx, v in enumerate(A):
    c = comp[v]
    if order == 0:
        swaps += idx - bit_sum(c)
    else:
        swaps += bit_sum(c - 1)
    bit_add(c, 1)
print(swaps)
