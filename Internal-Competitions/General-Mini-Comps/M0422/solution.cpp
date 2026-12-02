// M0422 Christmas Tree
// Minimum-sum colouring of a tree: colour each node with a
// positive integer (its cost), adjacent nodes different,
// minimise the sum.  By a theorem of Kubicka, some optimal
// colouring of an n-node tree uses at most log2(n) + 1
// colours, so with N <= 20000 a palette of 22 colours is
// more than sufficient.  Root the tree and DP over colours:
// dp[v][c] = c + sum over children of min_{c' != c} dp[child][c'].
// O(N * K^2) with K = 22.  The tree is traversed iteratively
// so deep chains cannot overflow the call stack.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    const int K = 22;
    const int INF = 1e9;
    vector<int> parent(N + 1, 0), order;
    order.reserve(N);
    vector<int> st{1};
    parent[1] = -1;
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        order.push_back(v);
        for (int to : adj[v]) if (to != parent[v]) {
            parent[to] = v;
            st.push_back(to);
        }
    }
    vector<array<int, 23>> dp(N + 1);
    for (int idx = N - 1; idx >= 0; idx--) {
        int v = order[idx];
        for (int c = 1; c <= K; c++) dp[v][c] = c;
        for (int to : adj[v]) if (to != parent[v]) {
            // two smallest child values for the c' != c minimum
            int best1 = INF, best2 = INF, argbest = -1;
            for (int c = 1; c <= K; c++) {
                if (dp[to][c] < best1) { best2 = best1; best1 = dp[to][c]; argbest = c; }
                else if (dp[to][c] < best2) { best2 = dp[to][c]; }
            }
            for (int c = 1; c <= K; c++) dp[v][c] += (c == argbest ? best2 : best1);
        }
    }
    int ans = INF;
    for (int c = 1; c <= K; c++) ans = min(ans, dp[1][c]);
    cout << ans << "\n";
    return 0;
}
