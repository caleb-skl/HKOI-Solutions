// NP1912 - Bracket Tree
// s_i is the bracket string on the root-to-i path; k_i counts the
// position pairs (l, r) with s_i[l..r] a correct bracket sequence.
// Let g[u] be the number of correct bracket sequences ending exactly
// at u within s_u. Then k_u = k_parent + g[u], since the substrings
// of s_u are those of s_parent plus those ending at u.
// g is computed with the reduction stack of the current path string
// maintained over a DFS: entering u pushes u, except that a ')'
// whose stack top is a '(' node v pops v instead -- v and u are then
// a matched pair, and the correct sequences ending at u are the pair
// (v, u) itself plus any correct sequence ending just before v
// concatenated in front: g[u] = 1 + g[parent[v]]. An unmatched ')'
// stays on the stack as a barrier. All stack changes are undone when
// the DFS leaves u. The traversal is iterative (paths can be 5e5
// long). Answer: XOR over u of u * k_u.
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("brackets.in", "r", stdin)) return 0;
    if (!freopen("brackets.out", "w", stdout)) return 0;

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string b;
    cin >> b;
    b = " " + b; // 1-indexed
    vector<vector<int>> child(n + 1);
    vector<int> parent(n + 1, 0);
    for (int u = 2; u <= n; u++) {
        int f;
        cin >> f;
        parent[u] = f;
        child[f].push_back(u);
    }

    vector<long long> g(n + 1, 0), kk(n + 1, 0);
    vector<int> st; // reduction stack of nodes on the current path
    st.reserve(n);
    long long ans = 0;

    // Iterative DFS with enter/exit events. On entry we record what
    // the exit event must undo: 0 = pop u itself, 1 = push back the
    // matched '(' node stored in aux.
    struct Frame { int u; int state; int aux; };
    vector<Frame> dfs;
    dfs.reserve(2 * (size_t)n);
    dfs.push_back({1, 0, 0});
    while (!dfs.empty()) {
        Frame fr = dfs.back();
        dfs.pop_back();
        int u = fr.u;
        if (fr.state == 0) {
            int undo = 0, aux = 0;
            if (b[u] == '(') {
                st.push_back(u);
            } else { // ')'
                if (!st.empty() && b[st.back()] == '(') {
                    int v = st.back();
                    st.pop_back();
                    g[u] = 1 + (parent[v] ? g[parent[v]] : 0);
                    undo = 1; aux = v;
                } else {
                    st.push_back(u); // unmatched ')' barrier
                }
            }
            kk[u] = (parent[u] ? kk[parent[u]] : 0) + g[u];
            ans ^= (long long)u * kk[u];
            dfs.push_back({u, 1, (undo << 30) | aux});
            for (int c : child[u]) dfs.push_back({c, 0, 0});
        } else {
            int undo = fr.aux >> 30, aux = fr.aux & ((1 << 30) - 1);
            if (undo == 1) {
                st.push_back(aux); // restore the matched '('
            } else {
                st.pop_back();     // remove u itself
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
