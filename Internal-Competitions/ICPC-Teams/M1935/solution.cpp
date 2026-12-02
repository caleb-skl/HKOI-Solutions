// M1935 Nice Graph
// A graph is nice iff exactly one vertex v is special: deg(v)
// >= 3, G - v has exactly deg(v) components, and each component
// is a chain of length >= 1 from its attachment vertex to a
// simple cycle of length >= 3 (a unicyclic component with
// exactly one vertex of degree 1 - the attachment - exactly one
// of degree 3 - the cycle vertex where the chain lands - and
// the rest of degree 2). Self-loops and parallel edges can
// never occur in such a graph ("no extra edge"), so they are
// rejected. The special vertex is located from any cycle: in a
// nice graph every cycle has exactly one vertex of degree 3
// (the rest have degree 2), and following that vertex's
// non-cycle edge along the chain of degree-2 vertices leads to
// v. The candidate is then verified directly against the
// definition; in a nice graph no other vertex can also be
// special (chain vertices have degree 2, cycle vertices'
// removal strands a path component).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<pair<int,int>> edges;
    edges.reserve(M);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        if (a == b) { cout << "No\n"; return 0; }
        if (a > b) swap(a, b);
        edges.push_back({a, b});
    }
    sort(edges.begin(), edges.end());
    for (int i = 1; i < M; i++) {
        if (edges[i] == edges[i - 1]) { cout << "No\n"; return 0; }
    }
    vector<vector<int>> adj(N + 1);
    vector<int> deg(N + 1, 0);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
        deg[e.first]++;
        deg[e.second]++;
    }
    // Leaf stripping to find the core (all cycles survive).
    vector<int> d = deg;
    queue<int> q;
    vector<char> removed(N + 1, 0);
    for (int v = 1; v <= N; v++) if (d[v] <= 1) q.push(v);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (removed[u]) continue;
        removed[u] = 1;
        for (int to : adj[u]) if (!removed[to]) {
            if (--d[to] == 1) q.push(to);
        }
    }
    int start = -1;
    for (int v = 1; v <= N; v++) if (!removed[v]) { start = v; break; }
    if (start == -1) { cout << "No\n"; return 0; }
    // Walk the core until a vertex repeats: that gives a cycle.
    vector<int> step(N + 1, -1);
    vector<int> walk;
    int cur = start, prev = -1;
    while (step[cur] == -1) {
        step[cur] = (int)walk.size();
        walk.push_back(cur);
        int nxt = -1;
        for (int to : adj[cur]) if (!removed[to] && to != prev) { nxt = to; break; }
        if (nxt == -1) { cout << "No\n"; return 0; }
        prev = cur;
        cur = nxt;
    }
    vector<int> cyc(walk.begin() + step[cur], walk.end());
    vector<char> inCyc(N + 1, 0);
    for (int v : cyc) inCyc[v] = 1;
    int c = -1;
    for (int v : cyc) {
        if (deg[v] != 2) {
            if (c != -1 || deg[v] != 3) { cout << "No\n"; return 0; }
            c = v;
        }
    }
    if (c == -1) { cout << "No\n"; return 0; }
    // Follow the chain from c to the candidate special vertex.
    int chainNext = -1;
    for (int to : adj[c]) if (!inCyc[to]) chainNext = to;
    if (chainNext == -1) { cout << "No\n"; return 0; }
    int cand = chainNext;
    prev = c;
    int guard = 0;
    while (deg[cand] == 2 && guard++ <= N + 5) {
        int nxt = adj[cand][0] == prev ? adj[cand][1] : adj[cand][0];
        prev = cand;
        cand = nxt;
    }
    int v = cand;
    if (deg[v] < 3) { cout << "No\n"; return 0; }
    // Verify v against the definition.
    vector<char> seen(N + 1, 0);
    seen[v] = 1;
    int components = 0;
    vector<int> stack2;
    vector<int> comp;
    for (int s = 1; s <= N; s++) {
        if (seen[s]) continue;
        components++;
        comp.clear();
        stack2.clear();
        stack2.push_back(s);
        seen[s] = 1;
        int attachCount = 0, attach = -1;
        long long degSum = 0;
        int cnt1 = 0, cnt3 = 0, theThree = -1;
        while (!stack2.empty()) {
            int u = stack2.back(); stack2.pop_back();
            comp.push_back(u);
            int du = 0;
            bool adjV = false;
            for (int to : adj[u]) {
                if (to == v) { adjV = true; continue; }
                du++;
                if (!seen[to]) { seen[to] = 1; stack2.push_back(to); }
            }
            if (adjV) { attachCount++; attach = u; }
            degSum += du;
            if (du == 1) cnt1++;
            else if (du == 3) { cnt3++; theThree = u; }
            else if (du != 2 && du != 0) { /* degree 0 or >= 4: fails below via counts */ }
        }
        bool ok = true;
        if (attachCount != 1) ok = false;
        if (degSum != 2LL * (long long)comp.size()) ok = false;  // edges == vertices
        if (cnt1 != 1 || cnt3 != 1) ok = false;
        // The unique degree-1 vertex must be the attachment, and the
        // degree-3 vertex must lie on the cycle: strip leaves inside
        // the component; what remains is the cycle.
        if (ok) {
            unordered_map<int,int> dd;
            for (int u : comp) {
                int du = 0;
                for (int to : adj[u]) if (to != v) du++;
                dd[u] = du;
            }
            queue<int> qq;
            unordered_set<int> gone;
            for (int u : comp) if (dd[u] <= 1) qq.push(u);
            while (!qq.empty()) {
                int u = qq.front(); qq.pop();
                if (gone.count(u)) continue;
                gone.insert(u);
                for (int to : adj[u]) if (to != v && !gone.count(to)) {
                    if (--dd[to] == 1) qq.push(to);
                }
            }
            int cycLen = (int)comp.size() - (int)gone.size();
            if (cycLen < 3) ok = false;
            if (gone.count(theThree)) ok = false;
            if (!gone.count(attach)) ok = false;
        }
        if (!ok) { cout << "No\n"; return 0; }
    }
    if (components != deg[v]) { cout << "No\n"; return 0; }
    cout << "Yes\n";
    return 0;
}
