#include <bits/stdc++.h>
using namespace std;

// PC2525: root the tree and build a persistent binary trie
// (bits 29..0) of the weights on each root path:
// version[v] = version[parent] with W_v inserted, every
// trie node storing a count. For a query (S, T, X) with
// l = lca(S, T), the weights on the path S-T are the
// multiset version[S] + version[T] - version[l] -
// version[parent(l)]; walking the trie with these four
// counts, at each bit prefer the child that makes the XOR
// bit 1 whenever its combined count is positive. LCA is
// binary lifting.

const int MAXB = 29;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> W(N + 1);
    for (int i = 1; i <= N; i++) cin >> W[i];
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // persistent trie storage
    int maxNodes = (N * 32) + 5;
    vector<array<int, 2>> child;
    child.reserve(maxNodes);
    vector<int> cnt;
    cnt.reserve(maxNodes);
    child.push_back({0, 0});  // node 0: null, count 0
    cnt.push_back(0);
    auto newNode = [&](int from) {
        child.push_back(child[from]);
        cnt.push_back(cnt[from]);
        return (int)child.size() - 1;
    };
    vector<int> version(N + 1, 0);
    function<int(int, int)> insert = [&](int prev, int val) {
        int root = newNode(prev);
        int curNew = root, curOld = prev;
        cnt[curNew] = cnt[curOld] + 1;
        for (int b = MAXB; b >= 0; b--) {
            int bit = (val >> b) & 1;
            int oldChild = child[curOld][bit];
            int nn = newNode(oldChild);
            cnt[nn] = cnt[oldChild] + 1;
            child[curNew][bit] = nn;
            curNew = nn;
            curOld = oldChild;
        }
        return root;
    };
    // iterative DFS for parent/depth/version
    const int LOG = 19;
    vector<array<int, 19>> up(N + 1);
    vector<int> depth(N + 1, 0);
    vector<int> parent(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> st = {1};
    parent[1] = 0;
    up[1].fill(0);
    version[1] = insert(0, W[1]);
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for (int to : adj[v]) {
            if (to == parent[v]) continue;
            parent[to] = v;
            depth[to] = depth[v] + 1;
            up[to][0] = v;
            for (int k = 1; k < LOG; k++) {
                int mid = up[to][k - 1];
                up[to][k] = mid ? up[mid][k - 1] : 0;
            }
            version[to] = insert(version[v], W[to]);
            st.push_back(to);
        }
    }
    up[1].fill(0);
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int d = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) if (d >> k & 1) a = up[a][k];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
        return parent[a];
    };
    int Q;
    cin >> Q;
    while (Q--) {
        int S, T, X;
        cin >> S >> T >> X;
        int l = lca(S, T);
        int pl = parent[l];
        int nS = version[S], nT = version[T], nL = version[l], nP = version[pl];
        int ans = 0;
        for (int b = MAXB; b >= 0; b--) {
            int xb = (X >> b) & 1;
            int want = xb ^ 1;  // child index that makes XOR bit 1
            int cS = child[nS][want], cT = child[nT][want], cL = child[nL][want], cP = child[nP][want];
            int have = cnt[cS] + cnt[cT] - cnt[cL] - cnt[cP];
            if (have > 0) {
                ans |= (1 << b);
                nS = cS; nT = cT; nL = cL; nP = cP;
            } else {
                int o = want ^ 1;
                nS = child[nS][o]; nT = child[nT][o]; nL = child[nL][o]; nP = child[nP][o];
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
