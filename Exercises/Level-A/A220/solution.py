import sys
from collections import defaultdict

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    dominoes = []
    idx = 1
    for _ in range(n):
        dominoes.append((data[idx], data[idx + 1]))
        idx += 2
    # Model as a multigraph on vertices 0..6; each domino is an edge.
    adj = defaultdict(list)  # vertex -> list of (neighbour, edge_id)
    degree = [0] * 7
    for eid, (a, b) in enumerate(dominoes):
        adj[a].append((b, eid))
        adj[b].append((a, eid))
        degree[a] += 1
        degree[b] += 1
    used_vertex = [v for v in range(7) if degree[v] > 0]
    # Connectivity: all used vertices in one component.
    seen = set()
    stack = [used_vertex[0]]
    seen.add(used_vertex[0])
    while stack:
        v = stack.pop()
        for w, _ in adj[v]:
            if w not in seen:
                seen.add(w)
                stack.append(w)
    odd = [v for v in used_vertex if degree[v] % 2 == 1]
    if len(seen) != len(used_vertex) or len(odd) not in (0, 2):
        print(-1)
        return
    start = odd[0] if odd else used_vertex[0]
    # Hierholzer's algorithm (iterative). The stack holds (vertex, edge used
    # to reach it); an edge is recorded into the circuit when its head vertex
    # is popped, and the circuit is reversed at the end.
    used_edge = [False] * n
    ptr = {v: 0 for v in used_vertex}
    circuit = []
    stack = [(start, -1)]
    while stack:
        v, eid_in = stack[-1]
        advanced = False
        while ptr[v] < len(adj[v]):
            w, eid = adj[v][ptr[v]]
            ptr[v] += 1
            if not used_edge[eid]:
                used_edge[eid] = True
                stack.append((w, eid))
                advanced = True
                break
        if not advanced:
            stack.pop()
            if eid_in != -1:
                circuit.append(eid_in)
    if len(circuit) != n:
        print(-1)
        return
    trail = circuit[::-1]
    # Orient each domino along the trail.
    out = []
    cur = start
    for eid in trail:
        a, b = dominoes[eid]
        if a == cur:
            out.append(f"{a} {b}")
            cur = b
        else:
            out.append(f"{b} {a}")
            cur = a
    sys.stdout.write("\n".join(out))

main()
