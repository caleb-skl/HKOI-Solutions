// M0642 Cells
// Cells are numbered in BFS order: the children of cell i form
// one consecutive block of IDs, blocks ordered by parent ID,
// starting at 1 + (C_0 + ... + C_{i-1}).  (A subtree is NOT a
// contiguous range in BFS order -- node 1's descendants in the
// sample are {1, 4, 5, 8, 9} -- so ancestor queries are
// answered with DFS entry/exit times over the implicitly
// stored tree: a is an ancestor of b iff tin[a] <= tin[b] and
// tout[b] <= tout[a].)  Up to 2,000,000 cells and 200,000
// queries; the DFS is iterative.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> C(N, 0);
    long long total = 1;
    for (int i = 0; i < N; i++) {
        cin >> C[i];
        total += C[i];
    }
    int V = (int)total;
    vector<int> childStart(V, 0);
    long long acc = 1;
    for (int i = 0; i < N; i++) {
        childStart[i] = (int)acc;
        acc += C[i];
    }
    vector<int> tin(V), tout(V);
    int timer = 0;
    // iterative DFS; stack entries are (node, next child offset)
    vector<pair<int, int>> st;
    st.reserve(V);
    st.push_back({0, 0});
    while (!st.empty()) {
        int v = st.back().first;
        int& k = st.back().second;
        if (k == 0) tin[v] = timer++;
        int ci = (v < N) ? C[v] : 0;
        if (k < ci) {
            int child = childStart[v] + k;
            k++;
            st.push_back({child, 0});
        } else {
            tout[v] = timer - 1;
            st.pop_back();
        }
    }
    int M;
    cin >> M;
    string out;
    out.reserve((size_t)M * 4);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        bool anc = (a != b) && tin[a] <= tin[b] && tout[b] <= tout[a];
        out += anc ? "Yes\n" : "No\n";
    }
    cout << out;
    return 0;
}
