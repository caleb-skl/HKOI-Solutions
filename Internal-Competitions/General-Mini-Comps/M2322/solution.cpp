#include <bits/stdc++.h>
using namespace std;

// M2322 Turf War (interactive). The graph is a tree (M = N-1) or a
// jellyfish (M = N, exactly one cycle), nodes numbered 1..N in the
// input. Alice and Bob alternately claim an unclaimed node adjacent
// to their own territory (each territory stays connected); Alice
// picks her initial node first, then Bob picks his, and in each
// round Alice moves first. A player with no frontier node passes
// (output 0; Bob's pass is read as 0). Alice must finish with
// strictly more nodes than Bob.
//
// Strategy:
//  1. Start node: if both players simply race to expand, node v
//     goes to whoever is closer, ties to Alice (she moves first in
//     every round), so against start b Alice's share is
//     #{v : dist(a,v) <= dist(b,v)} and Bob's is the complement
//     region R(a,b) = #{v : dist(b,v) < dist(a,v)}. Alice picks a
//     minimising Bob's best response. Bob's best response is a
//     neighbour of a except in rare jellyfish cases, and the
//     neighbour regions have closed forms: for a tree edge a-x the
//     region is the component of x in G-a; for a cycle edge it is
//     the total weight (attached-tree sizes) of the half of the
//     cycle nearer to x. So score(a) = max over neighbours x of
//     R(a,x) is computed for all a in O(N): leaf-peel to find the
//     cycle, hang every tree on its cycle node, use subtree sizes
//     and sliding window sums over the cycle. (On a tree this is
//     exactly the centroid criterion: score(a) is the largest
//     component of G-a. On a jellyfish a plain centroid is NOT
//     enough -- removing one node can leave a component > N/2,
//     while the race centre above still guarantees a majority
//     race share whenever one exists.)
//  2. Play: dynamic race. Every turn, BFS from Bob's current
//     territory through unclaimed nodes gives his true distance
//     dB(v) to every unclaimed node (paths through Alice's nodes
//     are blocked, unlike in the static race), and BFS from Alice's
//     territory gives, for each frontier node v, the size beyond(v)
//     of the unclaimed region she would enter through v. She claims
//     the frontier node with the smallest dB (most urgent: Bob is
//     about to take it, and taking it also cuts his expansion),
//     breaking ties by the largest beyond(v).
//
// The game always ends with every node claimed (in a connected
// graph, while any node is unclaimed some player has a frontier
// node), so the program tracks the claimed count and stops as soon
// as it reaches N.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // ---------- find the cycle by leaf peeling ----------
    vector<int> deg(N);
    for (int i = 0; i < N; i++) deg[i] = (int)adj[i].size();
    queue<int> q;
    vector<char> onCycle(N, 1);
    for (int i = 0; i < N; i++)
        if (deg[i] == 1) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        onCycle[u] = 0;
        for (int w : adj[u]) {
            if (onCycle[w] && --deg[w] == 1) q.push(w);
        }
    }
    vector<int> cycNodes;
    for (int i = 0; i < N; i++)
        if (onCycle[i]) cycNodes.push_back(i);

    // ---------- score(a) for every node; pick the minimum ----------
    int start = 0;
    if (cycNodes.empty()) {
        // Tree: score(v) = largest component of G - v.
        vector<int> parent(N, -1), order;
        order.reserve(N);
        order.push_back(0);
        parent[0] = 0;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            for (int w : adj[u])
                if (parent[w] == -1) { parent[w] = u; order.push_back(w); }
        }
        vector<int> sz(N, 1);
        for (int i = N - 1; i >= 0; i--) {
            int u = order[i];
            if (u != 0) sz[parent[u]] += sz[u];
        }
        int best = INT_MAX;
        for (int v = 0; v < N; v++) {
            int sc = N - sz[v];
            for (int w : adj[v])
                if (parent[w] == v) sc = max(sc, sz[w]);
            if (sc < best) { best = sc; start = v; }
        }
    } else {
        // Order the cycle.
        vector<int> cycOrder;
        vector<char> inCyc(N, 0);
        for (int c : cycNodes) inCyc[c] = 1;
        int c0 = cycNodes[0];
        cycOrder.push_back(c0);
        int prev = -1, cur = c0;
        while (true) {
            int nxt = -1;
            for (int w : adj[cur])
                if (inCyc[w] && w != prev) { nxt = w; break; }
            if (nxt == -1 || nxt == c0) break;
            cycOrder.push_back(nxt);
            prev = cur; cur = nxt;
        }
        int L = (int)cycOrder.size();
        vector<int> cycIdx(N, -1);
        for (int i = 0; i < L; i++) cycIdx[cycOrder[i]] = i;
        // BFS from all cycle nodes: parent/subtree sizes for the trees.
        vector<int> parent(N, -2), sub(N, 1), bfsOrder;
        bfsOrder.reserve(N);
        queue<int> qq;
        for (int c : cycNodes) { parent[c] = -1; qq.push(c); }
        while (!qq.empty()) {
            int u = qq.front(); qq.pop();
            bfsOrder.push_back(u);
            for (int w : adj[u])
                if (parent[w] == -2) { parent[w] = u; qq.push(w); }
        }
        for (int i = N - 1; i >= 0; i--) {
            int u = bfsOrder[i];
            if (parent[u] >= 0) sub[parent[u]] += sub[u];
        }
        // Sliding window sums of tree weights over the cycle.
        vector<long long> w2(2 * L), pref(2 * L + 1, 0);
        for (int i = 0; i < 2 * L; i++) w2[i] = sub[cycOrder[i % L]];
        for (int i = 0; i < 2 * L; i++) pref[i + 1] = pref[i] + w2[i];
        int half = L / 2;
        auto winFwd = [&](int i) { return pref[i + half + 1] - pref[i + 1]; };       // w[i+1..i+half]
        auto winBwd = [&](int i) { return pref[i + L] - pref[i + L - half]; };       // w[i-half..i-1]
        int best = INT_MAX;
        for (int v = 0; v < N; v++) {
            long long sc;
            if (inCyc[v]) {
                int i = cycIdx[v];
                sc = max(winFwd(i), winBwd(i));
                for (int w : adj[v])
                    if (!inCyc[w] && parent[w] == v) sc = max(sc, (long long)sub[w]);
            } else {
                sc = N - sub[v];
                for (int w : adj[v])
                    if (parent[w] == v) sc = max(sc, (long long)sub[w]);
            }
            if (sc < best) { best = (int)sc; start = v; }
        }
    }

    // ---------- play ----------
    vector<int> owner(N, 0); // 0 unclaimed, 1 Alice, 2 Bob
    owner[start] = 1;
    cout << start + 1 << "\n" << flush;
    int bobStart;
    if (!(cin >> bobStart)) return 0;
    --bobStart;
    owner[bobStart] = 2;
    int claimed = 2;

    vector<int> distB(N), distA(N), parA(N), szA(N), bfsA, bfsB;
    bfsA.reserve(N);
    bfsB.reserve(N);
    vector<int> stack;
    while (claimed < N) {
        // Bob's dynamic distances through unclaimed nodes.
        fill(distB.begin(), distB.end(), -1);
        bfsB.clear();
        for (int i = 0; i < N; i++)
            if (owner[i] == 2) { distB[i] = 0; bfsB.push_back(i); }
        for (size_t i = 0; i < bfsB.size(); i++) {
            int u = bfsB[i];
            for (int w : adj[u])
                if (owner[w] == 0 && distB[w] == -1) {
                    distB[w] = distB[u] + 1;
                    bfsB.push_back(w);
                }
        }
        // Alice's BFS forest over unclaimed nodes, for beyond(v).
        fill(distA.begin(), distA.end(), -1);
        bfsA.clear();
        for (int i = 0; i < N; i++)
            if (owner[i] == 1) { distA[i] = 0; parA[i] = -1; bfsA.push_back(i); }
        for (size_t i = 0; i < bfsA.size(); i++) {
            int u = bfsA[i];
            for (int w : adj[u])
                if (owner[w] == 0 && distA[w] == -1) {
                    distA[w] = distA[u] + 1;
                    parA[w] = u;
                    bfsA.push_back(w);
                }
        }
        for (int i = 0; i < N; i++) szA[i] = (owner[i] == 0) ? 1 : 0;
        for (int i = (int)bfsA.size() - 1; i >= 0; i--) {
            int u = bfsA[i];
            if (owner[u] == 0 && parA[u] >= 0 && owner[parA[u]] == 0)
                szA[parA[u]] += szA[u];
        }
        // Choose the move: frontier node with smallest dB, then largest beyond.
        int move = 0, bestDB = INT_MAX, bestBeyond = -1;
        for (int v = 0; v < N; v++) {
            if (owner[v] != 0 || distA[v] != 1) continue; // frontier = distA 1
            int db = (distB[v] == -1) ? INT_MAX : distB[v];
            int beyond = szA[v];
            if (db < bestDB || (db == bestDB && beyond > bestBeyond)) {
                bestDB = db; bestBeyond = beyond; move = v + 1;
            }
        }
        if (move != 0) {
            owner[move - 1] = 1;
            claimed++;
        }
        cout << move << "\n" << flush;
        if (claimed >= N) break;
        int bobMove;
        if (!(cin >> bobMove)) return 0;
        if (bobMove != 0) {
            owner[bobMove - 1] = 2;
            claimed++;
            if (claimed >= N) break;
        } else if (move == 0) {
            break; // both passed
        }
    }
    return 0;
}
