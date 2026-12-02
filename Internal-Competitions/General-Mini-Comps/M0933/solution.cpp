// M0933 Sharing
// Each person is asked by at most one other person, so in the
// graph of ask-pairs every vertex has in-degree at most 1 and
// every component has at most as many edges as vertices: each
// component is a tree or unicyclic.  The number of "sets" is
// the chromatic number: 1 if there are no pairs, 2 if every
// component is bipartite (trees and even cycles), and 3 if some
// component contains an odd cycle (unicyclic graphs are
// 3-colourable).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int X, Z;
        cin >> X >> Z;
        adj[X].push_back(Z);
        adj[Z].push_back(X);
    }
    if (M == 0) {
        cout << 1 << "\n";
        return 0;
    }
    vector<int> col(N + 1, -1);
    queue<int> q;
    for (int s = 1; s <= N; s++) {
        if (col[s] != -1) continue;
        col[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (col[v] == -1) {
                    col[v] = col[u] ^ 1;
                    q.push(v);
                } else if (col[v] == col[u]) {
                    cout << 3 << "\n";
                    return 0;
                }
            }
        }
    }
    cout << 2 << "\n";
    return 0;
}
