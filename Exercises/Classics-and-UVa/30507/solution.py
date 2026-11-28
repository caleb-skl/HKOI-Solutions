import sys

def solve_one(n, m, awake_line, edges):
    adj = {}
    nodes = set(awake_line)
    for a, b in edges:
        nodes.add(a)
        nodes.add(b)
        adj.setdefault(a, set()).add(b)
        adj.setdefault(b, set()).add(a)
    awake = set(awake_line)
    years = 0
    while len(awake) < len(nodes):
        waking = set()
        for v in nodes - awake:
            cnt = sum(1 for u in adj.get(v, ()) if u in awake)
            if cnt >= 3:
                waking.add(v)
        if not waking:
            return None
        awake |= waking
        years += 1
    return years

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n")]
    lines = [ln for ln in lines if ln != ""]
    out = []
    i = 0
    while i < len(lines):
        try:
            n = int(lines[i])
            m = int(lines[i + 1])
        except (ValueError, IndexError):
            break
        awake_line = lines[i + 2].replace(" ", "")
        edges = []
        j = i + 3
        while len(edges) < m and j < len(lines):
            e = lines[j].replace(" ", "")
            j += 1
            if len(e) >= 2:
                edges.append((e[0], e[1]))
        i = j
        years = solve_one(n, m, awake_line, edges)
        if years is None:
            out.append("THIS BRAIN NEVER WAKES UP")
        else:
            out.append(f"WAKE UP IN, {years}, YEARS")
    sys.stdout.write("\n".join(out))

main()
