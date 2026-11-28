import sys

def main():
    lines = sys.stdin.read().split("\n")
    if len(lines) < 2:
        return
    a = lines[0].strip()
    b = lines[1].strip()
    if not a or not b:
        print("")
        return
    # Build a suffix automaton of a.
    link = [-1]
    length = [0]
    nexts = [{}]
    mn = [10 ** 9]  # minimum end position in a for each state
    last = 0
    for i, ch in enumerate(a):
        cur = len(length)
        length.append(length[last] + 1)
        link.append(0)
        nexts.append({})
        mn.append(i)
        p = last
        while p != -1 and ch not in nexts[p]:
            nexts[p][ch] = cur
            p = link[p]
        if p == -1:
            link[cur] = 0
        else:
            q = nexts[p][ch]
            if length[p] + 1 == length[q]:
                link[cur] = q
            else:
                clone = len(length)
                length.append(length[p] + 1)
                link.append(link[q])
                nexts.append(dict(nexts[q]))
                mn.append(mn[q])
                while p != -1 and nexts[p].get(ch) == q:
                    nexts[p][ch] = clone
                    p = link[p]
                link[q] = link[cur] = clone
        last = cur
    # Longest common substring length by scanning b.
    v = 0
    l = 0
    best = 0
    for ch in b:
        if ch in nexts[v]:
            v = nexts[v][ch]
            l += 1
        else:
            while v != -1 and ch not in nexts[v]:
                v = link[v]
            if v == -1:
                v = 0
                l = 0
                continue
            l = length[v] + 1
            v = nexts[v][ch]
        if l > best:
            best = l
    if best == 0:
        print("")
        return
    subs = {b[i:i + best] for i in range(len(b) - best + 1)}
    for i in range(len(a) - best + 1):
        if a[i:i + best] in subs:
            print(a[i:i + best])
            return
    print("")

main()
