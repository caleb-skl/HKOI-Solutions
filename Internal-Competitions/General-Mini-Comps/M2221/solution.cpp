// M2221 Birthday Party
//
// A tree has N cities; city i stores a_i delicacies. If the party is
// held at city x, every delicacy must travel to x, so the total cost is
//   cost(x) = sum_i a_i * dist(i, x).
// Output the minimum cost and the smallest city attaining it.
//
// Rerooting DP. Root the tree at 1 and let sub[v] be the sum of a_i
// over v's subtree. A first pass computes cost(1) directly as
// sum_i a_i * depthDist(i). Moving the party across an edge (p, v) of
// length w, from p to its child v, brings every delicacy in v's subtree
// w closer and pushes all others w further away:
//   cost(v) = cost(p) + (totalA - 2 * sub[v]) * w.
// A second pass in parent-before-child order evaluates every city in
// O(N) total. Both passes are iterative, so a chain of 10^5 cities
// cannot overflow the call stack.
//
// Magnitudes: totalA <= 10^5 * 10^3 = 10^8 and distances are at most
// (N-1) * 10^5 < 10^10, so cost <= ~10^18 and int64 suffices.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<vector<pair<int, ll>>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<ll> a(N + 1);
    ll totalA = 0;
    for (int i = 1; i <= N; i++) {
        cin >> a[i];
        totalA += a[i];
    }

    // Iterative DFS from the root: record parent, incoming edge length
    // and a visit order (parents always before their children).
    vector<int> parent(N + 1, 0);
    vector<ll> pw(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> stack = {1};
    parent[1] = -1;
    while (!stack.empty()) {
        int v = stack.back();
        stack.pop_back();
        order.push_back(v);
        for (auto [to, w] : adj[v]) {
            if (to == parent[v]) continue;
            parent[to] = v;
            pw[to] = w;
            stack.push_back(to);
        }
    }

    // Reverse order: accumulate subtree weights.
    vector<ll> sub(N + 1);
    for (int i = 1; i <= N; i++) sub[i] = a[i];
    for (int i = N - 1; i >= 0; i--) {
        int v = order[i];
        if (parent[v] > 0) sub[parent[v]] += sub[v];
    }
    // cost(1) = sum_i a_i * dist(i, 1), from distances to the root.
    vector<ll> cost(N + 1, 0);
    vector<ll> depthDist(N + 1, 0);
    for (int i = 1; i < (int)order.size(); i++) {
        int v = order[i];
        depthDist[v] = depthDist[parent[v]] + pw[v];
    }
    cost[1] = 0;
    for (int i = 1; i <= N; i++) cost[1] += a[i] * depthDist[i];

    // Forward order: reroot across each edge.
    for (int i = 0; i < (int)order.size(); i++) {
        int v = order[i];
        for (auto [to, w] : adj[v]) {
            if (parent[to] == v) {
                cost[to] = cost[v] + (totalA - 2 * sub[to]) * w;
            }
        }
    }

    ll best = cost[1];
    int bestCity = 1;
    for (int i = 2; i <= N; i++) {
        if (cost[i] < best) {
            best = cost[i];
            bestCity = i;
        }
    }
    cout << best << "\n" << bestCity << "\n";
    return 0;
}
