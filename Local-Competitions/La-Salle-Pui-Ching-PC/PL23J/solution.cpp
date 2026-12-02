#include <bits/stdc++.h>
using namespace std;

struct Best {
    int dist;        // -1 = absent
    long long cnt;
};
static Best mergeBest(const Best& a, const Best& b) {
    if (a.dist < 0) return b;
    if (b.dist < 0) return a;
    if (a.dist > b.dist) return a;
    if (b.dist > a.dist) return b;
    return {a.dist, a.cnt + b.cnt};
}

struct TreeInfo {
    int n = 0;
    int d = 0;          // diameter
    int r = 0;          // radius = ceil(d/2)
    long long P = 0;    // number of diametral pairs
    vector<int> h;      // eccentricity per node
    vector<long long> f; // number of farthest nodes per node
};

static vector<int> bfsDist(const vector<vector<int>>& adj, int src) {
    vector<int> dist(adj.size(), -1);
    vector<int> q(adj.size());
    int qh = 0, qt = 0;
    dist[src] = 0;
    q[qt++] = src;
    while (qh < qt) {
        int u = q[qh++];
        for (int w : adj[u]) if (dist[w] < 0) {
            dist[w] = dist[u] + 1;
            q[qt++] = w;
        }
    }
    return dist;
}

static TreeInfo analyse(const vector<vector<int>>& adj) {
    TreeInfo T;
    int n = (int)adj.size();
    T.n = n;
    // diameter endpoints A, B
    auto d0 = bfsDist(adj, 0);
    int A = 0;
    for (int i = 0; i < n; i++) if (d0[i] > d0[A]) A = i;
    auto dA = bfsDist(adj, A);
    int B = A;
    for (int i = 0; i < n; i++) if (dA[i] > dA[B]) B = i;
    auto dB = bfsDist(adj, B);
    T.d = dA[B];
    T.r = (T.d + 1) / 2;
    T.h.assign(n, 0);
    vector<char> per(n, 0);
    for (int i = 0; i < n; i++) {
        T.h[i] = max(dA[i], dB[i]);
        if (T.h[i] == T.d) per[i] = 1;
    }
    // rerooting DP: for each node, (max distance to a peripheral node, count)
    vector<int> parent(n, -1), order;
    order.reserve(n);
    vector<int> st = {0};
    parent[0] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int w : adj[u]) if (parent[w] < 0) {
            parent[w] = u;
            st.push_back(w);
        }
    }
    vector<Best> down(n, {-1, 0}), up(n, {-1, 0});
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        Best cur{-1, 0};
        if (per[u]) cur = mergeBest(cur, {0, 1});
        for (int w : adj[u]) if (parent[w] == u) {
            if (down[w].dist >= 0) cur = mergeBest(cur, {down[w].dist + 1, down[w].cnt});
        }
        down[u] = cur;
    }
    T.f.assign(n, 0);
    for (int idx = 0; idx < n; idx++) {
        int u = order[idx];
        Best all = mergeBest(down[u], up[u]);
        T.f[u] = all.cnt; // all.dist == T.h[u]
        // gather children
        vector<int> childs;
        for (int w : adj[u]) if (parent[w] == u) childs.push_back(w);
        int m = childs.size();
        vector<Best> pre(m + 1, {-1, 0}), suf(m + 1, {-1, 0});
        for (int i = 0; i < m; i++) {
            Best c{-1, 0};
            if (down[childs[i]].dist >= 0) c = {down[childs[i]].dist + 1, down[childs[i]].cnt};
            pre[i + 1] = mergeBest(pre[i], c);
        }
        for (int i = m - 1; i >= 0; i--) {
            Best c{-1, 0};
            if (down[childs[i]].dist >= 0) c = {down[childs[i]].dist + 1, down[childs[i]].cnt};
            suf[i] = mergeBest(suf[i + 1], c);
        }
        for (int i = 0; i < m; i++) {
            int w = childs[i];
            Best cand = mergeBest(pre[i], suf[i + 1]);       // siblings via u
            cand = mergeBest(cand, up[u]);                    // above u
            if (per[u]) cand = mergeBest(cand, {0, 1});       // u itself
            if (cand.dist >= 0) up[w] = {cand.dist + 1, cand.cnt};
        }
    }
    long long sum = 0;
    for (int i = 0; i < n; i++) if (per[i]) sum += T.f[i];
    T.P = sum / 2;
    return T;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N1, N2;
    if (!(cin >> N1 >> N2)) return 0;
    vector<vector<int>> adj1(N1), adj2(N2);
    for (int i = 0; i < N1 - 1; i++) {
        int x, y; cin >> x >> y; --x; --y;
        adj1[x].push_back(y);
        adj1[y].push_back(x);
    }
    for (int i = 0; i < N2 - 1; i++) {
        int x, y; cin >> x >> y;
        x -= N1 + 1; y -= N1 + 1;
        adj2[x].push_back(y);
        adj2[y].push_back(x);
    }
    TreeInfo t1 = analyse(adj1), t2 = analyse(adj2);
    int d1 = t1.d, d2 = t2.d;
    int maxd = max(d1, d2);
    long long ans = 0;
    // Option I: joined diameter stays maxd with no cross pair reaching it
    if (t1.r + t2.r + 1 < maxd) {
        long long base = (d1 == maxd ? t1.P : 0) + (d2 == maxd ? t2.P : 0);
        ans = max(ans, base);
    }
    // height-indexed best f for tree 1: G1 exact height, F1 suffix max
    vector<long long> G1(maxd + 3, 0), F1(maxd + 3, 0);
    for (int u = 0; u < t1.n; u++) G1[t1.h[u]] = max(G1[t1.h[u]], t1.f[u]);
    for (int t = maxd + 1; t >= 0; t--) F1[t] = max(G1[t], F1[t + 1]);
    auto rangeBest = [&](int need) -> long long {
        if (need <= 0) return F1[0];
        if (need > maxd + 1) return 0;
        return F1[need];
    };
    // Option IIa: cross-dominated pairs, product f1 * f2
    for (int v = 0; v < t2.n; v++) {
        long long prod = t2.f[v] * rangeBest(maxd - 1 - t2.h[v]);
        ans = max(ans, prod);
    }
    // Option IIb: H == d1 exactly (needs d1 >= d2), bonus P1 (+ P2 if d1 == d2)
    if (d1 >= d2) {
        long long bestProd = 0;
        for (int v = 0; v < t2.n; v++) {
            int need = d1 - 1 - t2.h[v];
            if (need >= 0 && need <= maxd) bestProd = max(bestProd, t2.f[v] * G1[need]);
        }
        if (bestProd > 0) ans = max(ans, bestProd + t1.P + (d1 == d2 ? t2.P : 0));
    }
    // Option IIc: H == d2 exactly (needs d2 > d1), bonus P2
    if (d2 > d1) {
        long long bestProd = 0;
        for (int v = 0; v < t2.n; v++) {
            int need = d2 - 1 - t2.h[v];
            if (need >= 0 && need <= maxd) bestProd = max(bestProd, t2.f[v] * G1[need]);
        }
        if (bestProd > 0) ans = max(ans, bestProd + t2.P);
    }
    cout << ans << "\n";
    return 0;
}
