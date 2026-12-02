// M26CI I Like Spamming Copypasta
// Count permutations of the nodes of a tree whose every prefix
// induces a connected subgraph, modulo 1,000,000,007 (prime, > N).
//
// For a fixed first node r, root the tree at r. A valid ordering
// starting at r is exactly a heap ordering of that rooted tree
// (parent before children), counted by (N-1)! / prod_{v != r} sz_v
// where sz_v is the subtree size of v. The subtree size of v in
// the r-rooting is the size of the component of v after cutting
// the edge from v towards r, so each edge contributes one factor:
// the size of the component on the far side of the edge from r.
// Moving the root across an edge with side size s therefore
// multiplies the count by s / (N - s), which gives an O(N)
// rerooting pass once the count for one root is known.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 100000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if (N == 1) {
        cout << 1 << "\n";
        return 0;
    }
    // Iterative DFS from 0: parent order + subtree sizes.
    vector<int> parent(N, -1), order;
    order.reserve(N);
    vector<int> st = {0};
    parent[0] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int w : adj[u]) if (w != parent[u]) {
            parent[w] = u;
            st.push_back(w);
        }
    }
    vector<int> sz(N, 1);
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        for (int w : adj[u]) if (w != parent[u]) sz[u] += sz[w];
    }
    long long fact = 1;
    for (int i = 2; i <= N - 1; i++) fact = fact * i % MOD;
    long long T0 = fact;
    for (int v = 1; v < N; v++) T0 = T0 * modpow(sz[v], MOD - 2) % MOD;
    // Reroot: for child c of p (rooting at 0), T_c = T_p * sz_c / (N - sz_c).
    vector<long long> T(N, 0);
    T[0] = T0;
    long long ans = T0;
    for (int i = 0; i < N; i++) {
        int u = order[i];
        for (int w : adj[u]) if (w != parent[u]) {
            T[w] = T[u] * sz[w] % MOD * modpow(N - sz[w], MOD - 2) % MOD;
            ans += T[w];
            if (ans >= MOD) ans -= MOD;
        }
    }
    cout << ans % MOD << "\n";
    return 0;
}
