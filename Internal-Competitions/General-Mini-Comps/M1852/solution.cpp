// M1852 Parallel Traders
// Tariffs are paid only while carrying the phone, i.e. on the roads
// between the buy city and the sell city.  For a trip u -> v with
// w = LCA(u, v) and D[x] = tariff distance from the root, a buy at x
// and sell at y on the path gives:
//   y on the upward part (y ancestor of x): (p_y + D_y) - (p_x + D_x)
//   y on the downward part (x ancestor of y): (p_y - D_y) - (p_x - D_x)
//   x on the upward part, y on the downward part:
//       (p_y - D_y) - (p_x + D_x) + 2*D_w
// So with A = p - D and B = p + D, a segment summary keeps
// (mn, mx, best increase, best decrease) for both A and B; the answer
// combines the upward part's B-increase, the downward part's
// A-increase, and the cross term maxA_down - minB_up + 2*D_w.
// Heavy-light decomposition + segment tree, O(log^2 N) per query.
// Input format (as on the task page): N, then prices, then N-1 edges,
// then Q, then the queries.
#include <bits/stdc++.h>
using namespace std;

struct Seg {
    long long mnA, mxA, incA, decA;
    long long mnB, mxB, incB, decB;
};
Seg mergeSeg(const Seg& L, const Seg& R) {
    Seg r;
    r.mnA = min(L.mnA, R.mnA);
    r.mxA = max(L.mxA, R.mxA);
    r.incA = max({L.incA, R.incA, R.mxA - L.mnA});
    r.decA = max({L.decA, R.decA, L.mxA - R.mnA});
    r.mnB = min(L.mnB, R.mnB);
    r.mxB = max(L.mxB, R.mxB);
    r.incB = max({L.incB, R.incB, R.mxB - L.mnB});
    r.decB = max({L.decB, R.decB, L.mxB - R.mnB});
    return r;
}
Seg revSeg(const Seg& s) {
    return {s.mnA, s.mxA, s.decA, s.incA, s.mnB, s.mxB, s.decB, s.incB};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> price(N + 1);
    for (int i = 1; i <= N; i++) cin >> price[i];
    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    const int LOG = 19;
    vector<array<int, 19>> up(N + 1);
    vector<int> depth(N + 1, 0), parent(N + 1, 0), heavy(N + 1, -1), sz(N + 1, 0);
    vector<long long> distRoot(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> stack = {1};
    up[1].fill(0);
    while (!stack.empty()) {
        int x = stack.back(); stack.pop_back();
        order.push_back(x);
        for (auto [y, c] : adj[x]) if (y != parent[x]) {
            parent[y] = x;
            depth[y] = depth[x] + 1;
            distRoot[y] = distRoot[x] + c;
            up[y][0] = x;
            for (int k = 1; k < LOG; k++) up[y][k] = up[up[y][k - 1]][k - 1];
            stack.push_back(y);
        }
    }
    up[1].fill(0);
    for (int i = N - 1; i >= 0; i--) {
        int x = order[i];
        sz[x] = 1;
        int best = 0;
        for (auto [y, c] : adj[x]) if (y != parent[x]) {
            sz[x] += sz[y];
            if (sz[y] > best) { best = sz[y]; heavy[x] = y; }
        }
    }
    vector<int> head(N + 1), pos(N + 1);
    int curPos = 0;
    vector<pair<int, int>> st2 = {{1, 1}};
    while (!st2.empty()) {
        auto [x, h] = st2.back(); st2.pop_back();
        int cur = x;
        while (cur != -1) {
            head[cur] = h;
            pos[cur] = curPos++;
            for (auto [y, c] : adj[cur]) if (y != parent[cur] && y != heavy[cur])
                st2.push_back({y, y});
            cur = heavy[cur];
        }
    }
    int SZ = 1;
    while (SZ < N) SZ *= 2;
    const long long INFLL = (long long)4e18;
    vector<Seg> seg(2 * SZ, {INFLL, -INFLL, 0, 0, INFLL, -INFLL, 0, 0});
    for (int i = 1; i <= N; i++) {
        long long A = price[i] - distRoot[i];
        long long B = price[i] + distRoot[i];
        seg[SZ + pos[i]] = {A, A, 0, 0, B, B, 0, 0};
    }
    for (int i = SZ - 1; i >= 1; i--) seg[i] = mergeSeg(seg[i << 1], seg[i << 1 | 1]);
    auto rangeQuery = [&](int l, int r) {
        Seg left{INFLL, -INFLL, 0, 0, INFLL, -INFLL, 0, 0}, right = left;
        bool hasL = false, hasR = false;
        l += SZ; r += SZ;
        while (l <= r) {
            if (l % 2 == 1) { left = hasL ? mergeSeg(left, seg[l]) : seg[l]; hasL = true; l++; }
            if (r % 2 == 0) { right = hasR ? mergeSeg(seg[r], right) : seg[r]; hasR = true; r--; }
            l /= 2; r /= 2;
        }
        if (!hasL) return right;
        if (!hasR) return left;
        return mergeSeg(left, right);
    };
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) if (diff >> k & 1) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
        return parent[a];
    };
    int Q;
    cin >> Q;
    while (Q--) {
        int u, v;
        cin >> u >> v;
        int w = lca(u, v);
        // Upward part u -> w (travel order), B values
        Seg accUp{INFLL, -INFLL, 0, 0, INFLL, -INFLL, 0, 0};
        bool hasUp = false;
        int a = u;
        while (head[a] != head[w]) {
            Seg s = revSeg(rangeQuery(pos[head[a]], pos[a]));
            accUp = hasUp ? mergeSeg(accUp, s) : s;
            hasUp = true;
            a = parent[head[a]];
        }
        {
            Seg s = revSeg(rangeQuery(pos[w], pos[a]));
            accUp = hasUp ? mergeSeg(accUp, s) : s;
            hasUp = true;
        }
        // Downward part (w, v] (travel order), A values
        Seg accDown{INFLL, -INFLL, 0, 0, INFLL, -INFLL, 0, 0};
        bool hasDown = false;
        int b = v;
        while (head[b] != head[w]) {
            Seg s = rangeQuery(pos[head[b]], pos[b]);
            accDown = hasDown ? mergeSeg(s, accDown) : s;
            hasDown = true;
            b = parent[head[b]];
        }
        if (b != w) {
            Seg s = rangeQuery(pos[w] + 1, pos[b]);
            accDown = hasDown ? mergeSeg(s, accDown) : s;
            hasDown = true;
        }
        long long ans = 0;
        ans = max(ans, accUp.incB);
        if (hasDown) {
            ans = max(ans, accDown.incA);
            ans = max(ans, accDown.mxA - accUp.mnB + 2 * distRoot[w]);
        }
        cout << ans << "\n";
    }
    return 0;
}
