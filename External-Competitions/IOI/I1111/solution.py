import sys
from collections import deque

# IOI 2011 "Tropical Garden" (HKOI version). At each fountain the
# tourist takes the most beautiful trail except the one just
# arrived on; if that was the only trail, they go back along it.
# (The page's wording "most beautiful trail not taken before"
# contradicts its own sample route (1, 2, 1, 0), which reuses
# trail 0; the rule above reproduces both samples.) A route is
# determined by its starting fountain. For each query K, count the
# starting fountains whose walk is at fountain P after exactly K
# trails.
#
# States are directed trails (2M of them); the walk is a function
# f on states. Initial states are the best trail out of each start.
# The functional graph splits into cycles with trees feeding in;
# tree states are answered by counting initial states at exact
# reverse depths, cycle states by periodic counting over the
# entries of their cycle.

def solve():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    n = next(it); m = next(it); P = next(it)
    edges = []
    adj = [[] for _ in range(n)]  # node -> list of (edge id) sorted by id
    for eid in range(m):
        u = next(it); v = next(it)
        edges.append((u, v))
        adj[u].append(eid)
        adj[v].append(eid)
    q = next(it)
    queries = [next(it) for _ in range(q)]
    # state 2*eid = u->v, 2*eid+1 = v->u
    S = 2 * m
    head = [0] * S
    tail = [0] * S
    for eid, (u, v) in enumerate(edges):
        tail[2 * eid] = u; head[2 * eid] = v
        tail[2 * eid + 1] = v; head[2 * eid + 1] = u
    def other_end(eid, node):
        u, v = edges[eid]
        return v if u == node else u
    # best edge at each node (smallest id), and best excluding one
    f = [0] * S
    for s in range(S):
        node = head[s]
        e_in = s // 2
        lst = adj[node]
        if len(lst) == 1:
            e_out = lst[0]
        else:
            e_out = lst[0] if lst[0] != e_in else lst[1]
        nxt = other_end(e_out, node)
        f[s] = 2 * e_out if edges[e_out][0] == node else 2 * e_out + 1
        # fix orientation: state id for node->nxt
        u, v = edges[e_out]
        f[s] = (2 * e_out) if (u == node and v == nxt) else (2 * e_out + 1)
    w0 = [0] * S
    iso_start = 0  # starts with no trails (only matters for K=0 at P)
    for node in range(n):
        if adj[node]:
            e0 = adj[node][0]
            u, v = edges[e0]
            st = (2 * e0) if u == node else (2 * e0 + 1)
            w0[st] += 1
        elif node == P:
            iso_start = 1
    # reverse graph
    radj = [[] for _ in range(S)]
    indeg = [0] * S
    for s in range(S):
        radj[f[s]].append(s)
        indeg[f[s]] += 1
    # topological removal -> cycle states
    dist = [0] * S  # steps to cycle (0 for cycle states)
    on_cycle = [True] * S
    dq = deque([s for s in range(S) if indeg[s] == 0])
    topo = []
    while dq:
        u = dq.popleft()
        on_cycle[u] = False
        topo.append(u)
        v = f[u]
        indeg[v] -= 1
        if indeg[v] == 0:
            dq.append(v)
    for u in topo:
        dist[u] = dist[f[u]] + 1
    # cycle id and position
    cyc_id = [-1] * S
    cyc_pos = [0] * S
    cycles = []
    for s in range(S):
        if on_cycle[s] and cyc_id[s] == -1:
            cyc = []
            u = s
            while cyc_id[u] == -1:
                cyc_id[u] = len(cycles)
                cyc_pos[u] = len(cyc)
                cyc.append(u)
                u = f[u]
            cycles.append(cyc)
    # entries per cycle: (entry position, dist, weight)
    cyc_entries = [[] for _ in cycles]
    for s in range(S):
        if w0[s] == 0:
            continue
        if on_cycle[s]:
            cyc_entries[cyc_id[s]].append((cyc_pos[s], 0, w0[s]))
        else:
            # walk to cycle entry
            u = s
            d = 0
            while not on_cycle[u]:
                u = f[u]
                d += 1
            cyc_entries[cyc_id[u]].append((cyc_pos[u], d, w0[s]))
    # reverse-depth counts for tree states that are queried
    # (states with head == P and not on a cycle): BFS up the reverse
    # tree recording exact depths of initial states
    tree_depth_counts = {}
    def depth_counts(x):
        cnt = {}
        dq = deque([(x, 0)])
        seen = {x}
        while dq:
            u, d = dq.popleft()
            if w0[u]:
                cnt[d] = cnt.get(d, 0) + w0[u]
            for pre in radj[u]:
                if not on_cycle[pre] and pre not in seen:
                    seen.add(pre)
                    dq.append((pre, d + 1))
        return cnt
    incoming = [s for s in range(S) if head[s] == P]
    for x in incoming:
        if not on_cycle[x]:
            tree_depth_counts[x] = depth_counts(x)
    answers = {}
    out = []
    for K in queries:
        if K in answers:
            out.append(str(answers[K]))
            continue
        if K == 0:
            ans = 1  # the empty route starting (and ending) at P
            answers[K] = ans
            out.append(str(ans))
            continue
        t = K - 1
        ans = 0
        for x in incoming:
            if not on_cycle[x]:
                ans += tree_depth_counts[x].get(t, 0)
            else:
                cyc = cycles[cyc_id[x]]
                Lc = len(cyc)
                px = cyc_pos[x]
                for (p, d, w) in cyc_entries[cyc_id[x]]:
                    off = (px - p) % Lc
                    first = d + off
                    if t >= first and (t - first) % Lc == 0:
                        ans += w
        answers[K] = ans
        out.append(str(ans))
    sys.stdout.write("\n".join(out))

solve()
