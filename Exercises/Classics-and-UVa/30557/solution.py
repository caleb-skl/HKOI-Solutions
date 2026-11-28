import sys

def winnable(n, energy, adj):
    if n == 1:
        return True
    # Bellman-Ford style longest-energy relaxation: keep, for each room,
    # the best energy achievable on reaching it (must stay > 0). Rooms in
    # a reachable positive cycle can be pumped arbitrarily; if the target
    # is reachable from such a cycle it is winnable.
    best = [None] * n
    best[0] = 100
    for _ in range(n):
        changed = False
        for u in range(n):
            if best[u] is None:
                continue
            for v in adj[u]:
                cand = best[u] + energy[v]
                if cand > 0 and (best[v] is None or cand > best[v]):
                    best[v] = cand
                    changed = True
        if not changed:
            break
    # one more round: rooms still improvable are on/after a positive cycle
    hot = set()
    for u in range(n):
        if best[u] is None:
            continue
        for v in adj[u]:
            cand = best[u] + energy[v]
            if cand > 0 and (best[v] is None or cand > best[v]):
                hot.add(v)
    if best[n - 1] is not None:
        return True
    # can a "hot" room reach the target?
    seen = set(hot)
    stack = list(hot)
    while stack:
        u = stack.pop()
        if u == n - 1:
            return True
        for v in adj[u]:
            if v not in seen:
                seen.add(v)
                stack.append(v)
    return False

def main():
    data = sys.stdin.read().replace("\r", "").split("\n")
    nums = []
    # The room lines have variable length, so parse line by line.
    lines = [ln for ln in data]
    out = []
    i = 0
    while i < len(lines):
        ln = lines[i].strip()
        i += 1
        if not ln:
            continue
        try:
            n = int(ln)
        except ValueError:
            continue
        if n == -1:
            break
        energy = []
        adj = []
        ok = True
        for _ in range(n):
            while i < len(lines) and lines[i].strip() == "":
                i += 1
            if i >= len(lines):
                ok = False
                break
            parts = list(map(int, lines[i].split()))
            i += 1
            energy.append(parts[0])
            k = parts[1] if len(parts) > 1 else 0
            adj.append([x - 1 for x in parts[2:2 + k]])
        if not ok:
            break
        out.append("winnable" if winnable(n, energy, adj) else "hopeless")
    sys.stdout.write("\n".join(out))

main()
