// M1954 Propagation
// Query: x = (y + previous answer) mod N; answer = sum of a_j over the nodes
// j in the subtree of x at depth exactly depth[x] + t.
// Euler tour turns each subtree into a contiguous tin interval; nodes are
// grouped by depth (sorted by tin, prefix sums of a), so a query is two
// binary searches. O((N + Q) log N).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("propagation.in", "r", stdin)) return 0;
    if (!freopen("propagation.out", "w", stdout)) return 0;

    int N, Q;
    if (!(cin >> N >> Q)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    vector<vector<int>> child(N);
    for (int i = 1; i < N; i++) {
        int p; cin >> p;
        child[p].push_back(i);
    }
    vector<int> depth(N, 0), tin(N), tout(N);
    int timer = 0, maxDepth = 0;
    // iterative DFS (parents have smaller indices, but depth still needs a pass)
    vector<pair<int, int>> st; // (node, next child index)
    st.reserve(N);
    st.emplace_back(0, 0);
    vector<int> it(N, 0);
    while (!st.empty()) {
        int u = st.back().first;
        if (it[u] == 0) {
            tin[u] = timer++;
            maxDepth = max(maxDepth, depth[u]);
        }
        if (it[u] < (int)child[u].size()) {
            int v = child[u][it[u]++];
            depth[v] = depth[u] + 1;
            st.emplace_back(v, 0);
        } else {
            tout[u] = timer - 1;
            st.pop_back();
        }
    }
    // per-depth lists of (tin, prefix sum of a)
    vector<vector<int>> depTin(maxDepth + 1);
    vector<vector<long long>> depPref(maxDepth + 1);
    vector<int> cnt(maxDepth + 1, 0);
    for (int i = 0; i < N; i++) cnt[depth[i]]++;
    for (int d = 0; d <= maxDepth; d++) {
        depTin[d].resize(cnt[d]);
        depPref[d].resize(cnt[d] + 1, 0);
    }
    vector<int> fill(maxDepth + 1, 0);
    vector<int> nodeAtTin(N);
    for (int i = 0; i < N; i++) nodeAtTin[tin[i]] = i;
    for (int t = 0; t < N; t++) {
        int u = nodeAtTin[t], d = depth[u];
        int k = fill[d]++;
        depTin[d][k] = t;
        depPref[d][k + 1] = depPref[d][k] + a[u];
    }
    long long ans = 0;
    for (int i = 0; i < Q; i++) {
        long long y, tt;
        cin >> y >> tt;
        int x = (int)((y + ans) % N);
        long long d = (long long)depth[x] + tt;
        ans = 0;
        if (d <= maxDepth) {
            const vector<int> &v = depTin[(size_t)d];
            int lo = lower_bound(v.begin(), v.end(), tin[x]) - v.begin();
            int hi = upper_bound(v.begin(), v.end(), tout[x]) - v.begin();
            ans = depPref[(size_t)d][hi] - depPref[(size_t)d][lo];
        }
        cout << ans << '\n';
    }
    return 0;
}
