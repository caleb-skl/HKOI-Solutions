// M24BD Declaration Sorting (the variant served on the majority of
// loads, including every load after the first two -- see README).
// A program is invalid iff some directed cycle in the dependency
// graph passes through a variable declaration. A node lies on a
// directed cycle iff its strongly connected component has size
// >= 2 (self-loops are excluded by the input, X != Y). So the
// program is invalid iff some SCC of size >= 2 contains a variable
// node (variables are 1..V, functions V+1..V+F). Kosaraju with
// iterative DFS for N <= 2e5 nodes and D <= 2e5 edges.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int V, F, D;
    if (!(cin >> V >> F >> D)) return 0;
    int N = V + F;
    vector<vector<int>> g(N + 1), rg(N + 1);
    for (int i = 0; i < D; i++) {
        int X, Y; cin >> X >> Y;
        g[X].push_back(Y);
        rg[Y].push_back(X);
    }
    vector<char> used(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    vector<int> stack;
    vector<size_t> itidx;
    for (int s = 1; s <= N; s++) {
        if (used[s]) continue;
        stack.push_back(s);
        itidx.push_back(0);
        used[s] = 1;
        while (!stack.empty()) {
            int u = stack.back();
            size_t &k = itidx.back();
            if (k < g[u].size()) {
                int v = g[u][k++];
                if (!used[v]) {
                    used[v] = 1;
                    stack.push_back(v);
                    itidx.push_back(0);
                }
            } else {
                order.push_back(u);
                stack.pop_back();
                itidx.pop_back();
            }
        }
    }
    vector<int> comp(N + 1, -1);
    int cid = 0;
    vector<int> st;
    for (int i = N - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] != -1) continue;
        st.push_back(s);
        comp[s] = cid;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : rg[u]) if (comp[v] == -1) {
                comp[v] = cid;
                st.push_back(v);
            }
        }
        cid++;
    }
    // Count SCC sizes and variable membership directly.
    vector<int> sz(cid, 0);
    vector<char> hasVar(cid, 0);
    for (int u = 1; u <= N; u++) {
        sz[comp[u]]++;
        if (u <= V) hasVar[comp[u]] = 1;
    }
    bool invalid = false;
    for (int c = 0; c < cid; c++)
        if (sz[c] >= 2 && hasVar[c]) invalid = true;
    cout << (invalid ? "Please learn ++++C" : "Great") << "\n";
    return 0;
}
