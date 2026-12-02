#include <bits/stdc++.h>
using namespace std;

// NP1813: binary search the answer X; check(X) greedily counts
// edge-disjoint paths of length >= X in a bottom-up pass.
// For each node, child contributions (open path length from the child
// plus the connecting edge) are processed as follows:
//   - a contribution >= X is already a complete track: count and cut;
//   - otherwise pair contributions through this node: repeatedly take
//     the largest remaining value r and pair it with the smallest
//     partner >= X - r (each pair is one track); if r has no partner,
//     no pair is possible here and r is passed up as the open path.
int n, m;
vector<vector<pair<int,int>>> adj;

bool check(long long X, const vector<int> &order, const vector<int> &parent,
           const vector<int> &pw) {
    vector<long long> up(n + 1, 0);
    long long cnt = 0;
    vector<long long> vals;
    vals.reserve(8);
    for (int u : order) {
        vals.clear();
        for (auto [v, w] : adj[u]) {
            if (v == parent[u]) continue;
            if (up[v] < 0) continue;
            vals.push_back(up[v] + w);
        }
        sort(vals.begin(), vals.end());
        multiset<long long> ms(vals.begin(), vals.end());
        long long open = 0;
        while (!ms.empty()) {
            auto it = prev(ms.end());
            long long r = *it;
            ms.erase(it);
            if (r >= X) { cnt++; continue; } // single complete track
            if (ms.empty()) { open = r; break; }
            auto pit = ms.lower_bound(X - r);
            if (pit == ms.end()) { open = r; break; } // no pair possible
            cnt++;
            ms.erase(pit);
        }
        up[u] = open;
        if (cnt >= m) return true;
    }
    return cnt >= m;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("track.in", "r", stdin)) return 0;
    if (!freopen("track.out", "w", stdout)) return 0;
    if (!(cin >> n >> m)) return 0;
    adj.assign(n + 1, {});
    long long total = 0;
    for (int i = 0; i < n - 1; i++) {
        int a, b, l;
        cin >> a >> b >> l;
        adj[a].push_back({b, l});
        adj[b].push_back({a, l});
        total += l;
    }
    // iterative DFS from root 1: parent, edge weight to parent, postorder
    vector<int> parent(n + 1, 0), pw(n + 1, 0), order;
    order.reserve(n);
    vector<int> st = {1};
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (auto [v, w] : adj[u])
            if (v != parent[u]) { parent[v] = u; pw[v] = w; st.push_back(v); }
    }
    reverse(order.begin(), order.end()); // postorder
    long long lo = 0, hi = total + 1; // hi infeasible
    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (check(mid, order, parent, pw)) lo = mid;
        else hi = mid;
    }
    cout << lo << "\n";
    return 0;
}
