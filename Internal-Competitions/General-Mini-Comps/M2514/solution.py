import sys
sys.setrecursionlimit(1000000)

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    A = data[1:1 + n]
    edges = []
    adj = [[] for _ in range(n)]
    idx = 1 + n
    for _ in range(n - 1):
        u = data[idx] - 1; v = data[idx + 1] - 1; idx += 2
        edges.append((u, v))
        adj[u].append(v)
        adj[v].append(u)
    bal = [2 * a - 1 for a in A]
    parent = [-1] * n
    children = [[] for _ in range(n)]
    order = [0]
    parent[0] = -2
    for u in order:
        for w in adj[u]:
            if parent[w] == -1:
                parent[w] = u
                children[u].append(w)
                order.append(w)
    # DP over balances of the open (upward) component of each subtree.
    # G_u[b] = max (covered houses in closed districts of u's subtree
    #               + size of u's open component) over configurations whose
    #               open component has balance b.
    # H_u[b] = max (covered houses in closed districts) for the same.
    # Closing u's component gains G_u[b] if b >= 0 else H_u[b].
    dpG = [None] * n
    dpH = [None] * n
    best_closed = [0] * n
    for u in reversed(order):
        G = {bal[u]: 1}
        H = {bal[u]: 0}
        for v in children[u]:
            Gv, Hv = dpG[v], dpH[v]
            cb = best_closed[v]
            nG = {}
            nH = {}
            for b, g in G.items():
                h = H[b]
                # cut edge u-v: v's component closes inside its subtree
                ng = g + cb
                if ng > nG.get(b, -10 ** 18):
                    nG[b] = ng
                nh = h + cb
                if nh > nH.get(b, -10 ** 18):
                    nH[b] = nh
                # keep edge u-v: merge v's open component into u's
                for bv, gv in Gv.items():
                    nb = b + bv
                    ng = g + gv
                    if ng > nG.get(nb, -10 ** 18):
                        nG[nb] = ng
                    nh = h + Hv[bv]
                    if nh > nH.get(nb, -10 ** 18):
                        nH[nb] = nh
            G, H = nG, nH
        dpG[u] = G
        dpH[u] = H
        best_closed[u] = max([g for b, g in G.items() if b >= 0] +
                             [h for b, h in H.items() if b < 0])
    answer = best_closed[0]
    # Reconstruction: walk down choosing, for each node, how each child was
    # combined, using the stored DP tables.
    districts = []
    def build(u, mode, b):
        # returns the list of nodes in u's open component
        if mode == 'closed':
            # pick the best closing balance
            cands = [(g, bb, 'G') for bb, g in dpG[u].items() if bb >= 0] + \
                    [(h, bb, 'H') for bb, h in dpH[u].items() if bb < 0]
            _, b, mode = max(cands)
        target = (dpG[u] if mode == 'G' else dpH[u])[b]
        # redo the merges forward, storing intermediate tables
        tables = [({bal[u]: 1}, {bal[u]: 0})]
        for v in children[u]:
            Gc, Hc = tables[-1]
            Gv, Hv = dpG[v], dpH[v]
            cb = best_closed[v]
            nG = {}
            nH = {}
            for bb, g in Gc.items():
                h = Hc[bb]
                if g + cb > nG.get(bb, -10 ** 18):
                    nG[bb] = g + cb
                if h + cb > nH.get(bb, -10 ** 18):
                    nH[bb] = h + cb
                for bv, gv in Gv.items():
                    nb = bb + bv
                    if g + gv > nG.get(nb, -10 ** 18):
                        nG[nb] = g + gv
                    if h + Hv[bv] > nH.get(nb, -10 ** 18):
                        nH[nb] = h + Hv[bv]
            tables.append((nG, nH))
        # walk backwards
        decisions = []
        cur_b = b
        cur_val = target
        for i in range(len(children[u]) - 1, -1, -1):
            v = children[u][i]
            Gprev, Hprev = tables[i]
            Gv, Hv = dpG[v], dpH[v]
            cb = best_closed[v]
            found = None
            for bb, g in Gprev.items():
                h = Hprev[bb]
                base = g if mode == 'G' else h
                if bb == cur_b and base + cb == cur_val:
                    found = ('cut', bb, base)
                    break
                for bv, gv in Gv.items():
                    if bb + bv == cur_b:
                        add = gv if mode == 'G' else Hv[bv]
                        if base + add == cur_val:
                            found = ('merge', bb, base, bv)
                            break
                if found:
                    break
            assert found is not None, (u, mode, b, i)
            decisions.append((v, found))
            cur_b = found[1]
            cur_val = found[2]
        assert cur_b == bal[u]
        open_nodes = [u]
        for v, found in decisions:
            if found[0] == 'cut':
                sub = build(v, 'closed', None)
                districts.append(sub)
            else:
                open_nodes += build(v, mode, found[3])
        return open_nodes
    root_open = build(0, 'closed', None)
    districts.append(root_open)
    out = [str(answer), str(len(districts))]
    for d in districts:
        out.append(str(len(d)) + " " + " ".join(str(x + 1) for x in d))
    sys.stdout.write("\n".join(out) + "\n")

if __name__ == "__main__":
    solve()
