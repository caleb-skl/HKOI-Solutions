import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    a = data[1:1 + n]
    MAX_BIT = 30  # a_i <= 10^9 < 2^30; bit 30 down to 0 covers every value
    child0 = [-1]  # children of each trie node; node 0 is the root
    child1 = [-1]

    def insert(x):
        node = 0
        for b in range(MAX_BIT, -1, -1):
            if (x >> b) & 1:
                nxt = child1[node]
                if nxt == -1:
                    nxt = len(child0)
                    child0.append(-1)
                    child1.append(-1)
                    child1[node] = nxt
                node = nxt
            else:
                nxt = child0[node]
                if nxt == -1:
                    nxt = len(child0)
                    child0.append(-1)
                    child1.append(-1)
                    child0[node] = nxt
                node = nxt

    def max_xor(x):
        node = 0
        res = 0
        for b in range(MAX_BIT, -1, -1):
            bit = (x >> b) & 1
            # Prefer the child with the opposite bit: it sets this XOR bit.
            if bit == 0:
                if child1[node] != -1:
                    res |= 1 << b
                    node = child1[node]
                else:
                    node = child0[node]
            else:
                if child0[node] != -1:
                    res |= 1 << b
                    node = child0[node]
                else:
                    node = child1[node]
        return res

    insert(a[0])
    best = 0
    for x in a[1:]:
        v = max_xor(x)
        if v > best:
            best = v
        insert(x)
    print(best)

main()
