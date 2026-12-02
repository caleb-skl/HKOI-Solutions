// M1422 God of Fortune
// Adding c to node x adds -c to its children, +c to its grandchildren,
// and so on, alternating with depth. The contribution of an update at
// an ancestor u to a node v is c * (-1)^(depth(v) - depth(u))
//   = (-1)^depth(v) * c * (-1)^depth(u).
// So: Euler-tour the tree, range-add c * (-1)^depth(u) over the
// subtree of u (Fenwick, range add / point query), and a query at v
// answers l_v + (-1)^depth(v) * (point value at tin[v]).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct BIT {
    int n;
    vector<ll> b;
    BIT(int n = 0) { init(n); }
    void init(int n_) { n = n_; b.assign(n + 2, 0); }
    void add(int idx, ll val) {
        for (; idx <= n; idx += idx & -idx) b[idx] += val;
    }
    void rangeAdd(int l, int r, ll val) {
        add(l, val);
        if (r + 1 <= n) add(r + 1, -val);
    }
    ll pointQuery(int idx) const {
        ll s = 0;
        for (int i = idx; i > 0; i -= i & -i) s += b[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> init(n + 1);
    for (int i = 1; i <= n; i++) cin >> init[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> tin(n + 1), tout(n + 1), depth(n + 1, 0);
    int timer = 0;
    // iterative DFS
    vector<pair<int, int>> st; // (node, iterator index)
    vector<int> parent(n + 1, 0);
    st.push_back({1, 0});
    parent[1] = -1;
    while (!st.empty()) {
        int v = st.back().first;
        int &idx = st.back().second;
        if (idx == 0) tin[v] = ++timer;
        if (idx < (int)adj[v].size()) {
            int to = adj[v][idx++];
            if (to == parent[v]) continue;
            parent[to] = v;
            depth[to] = depth[v] + 1;
            st.push_back({to, 0});
        } else {
            tout[v] = timer;
            st.pop_back();
        }
    }
    BIT bit(n + 2);
    for (int i = 0; i < m; i++) {
        int type;
        cin >> type;
        if (type == 1) {
            int x;
            ll c;
            cin >> x >> c;
            ll w = (depth[x] % 2 == 0) ? c : -c; // c * (-1)^depth(x)
            bit.rangeAdd(tin[x], tout[x], w);
        } else {
            int x;
            cin >> x;
            ll s = bit.pointQuery(tin[x]);
            ll ans = init[x] + ((depth[x] % 2 == 0) ? s : -s);
            cout << ans << '\n';
        }
    }
    return 0;
}
