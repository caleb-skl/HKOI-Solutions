import sys
from collections import deque

def main():
    lines = [ln.rstrip("\r") for ln in sys.stdin.read().split("\n")]
    lines = [ln for ln in lines if ln != ""]
    if not lines:
        return
    head = lines[0].split()
    N = int(head[0])
    M = int(head[1])
    patterns = lines[1:1 + M]
    alphabet = sorted(set("".join(patterns)))
    # Aho-Corasick trie
    nxt = [{}]
    out = [0]
    for pat in patterns:
        node = 0
        for ch in pat:
            if ch not in nxt[node]:
                nxt[node][ch] = len(nxt)
                nxt.append({})
                out.append(0)
            node = nxt[node][ch]
        out[node] += 1
    # failure links
    link = [0] * len(nxt)
    dq = deque()
    for ch, v in nxt[0].items():
        link[v] = 0
        dq.append(v)
    order = []
    while dq:
        u = dq.popleft()
        order.append(u)
        for ch, v in nxt[u].items():
            f = link[u]
            while f and ch not in nxt[f]:
                f = link[f]
            link[v] = nxt[f].get(ch, 0)
            dq.append(v)
    for u in order:
        out[u] += out[link[u]]
    # completed transition function for the pattern alphabet
    trans = []
    for u in range(len(nxt)):
        row = {}
        for ch in alphabet:
            v = u
            while v and ch not in nxt[v]:
                v = link[v]
            row[ch] = nxt[v].get(ch, 0)
        trans.append(row)
    # BFS over (node, occurrences capped at N)
    seen = [bytearray(N) for _ in range(len(nxt))]
    dq = deque()
    dq.append((0, 0, 0))  # node, count, length
    seen[0][0] = 1
    while dq:
        node, cnt, length = dq.popleft()
        for ch in alphabet:
            v = trans[node][ch]
            c2 = cnt + out[v]
            if c2 >= N:
                print(length + 1)
                return
            if not seen[v][c2]:
                seen[v][c2] = 1
                dq.append((v, c2, length + 1))
    print(-1)

main()
