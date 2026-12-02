// M25AH Hop on all the Double-Deckers!
// Stops are vertices; each route contributes unit-time edges between
// consecutive stops (both directions), and traversing an edge of a
// route with model d marks model d as ridden. BFS over
// (stop, mask of ridden models): is (stop 1, full mask) reachable
// within T minutes?
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K, T;
    if (!(cin >> N >> M >> K >> T)) return 0;
    vector<vector<pair<int,int>>> adj(N + 1);  // (to, model bit)
    for (int i = 0; i < M; i++) {
        int C, D; cin >> C >> D;
        vector<int> S(C);
        for (int j = 0; j < C; j++) cin >> S[j];
        int bit = 1 << (D - 1);
        for (int j = 0; j + 1 < C; j++) {
            adj[S[j]].push_back({S[j + 1], bit});
            adj[S[j + 1]].push_back({S[j], bit});
        }
    }
    int FULL = (1 << K) - 1;
    vector<vector<int>> dist(N + 1, vector<int>(1 << K, -1));
    queue<pair<int,int>> q;
    dist[1][0] = 0; q.push({1, 0});
    while (!q.empty()) {
        auto [v, mask] = q.front(); q.pop();
        int d = dist[v][mask];
        if (d == T) continue;
        for (auto [to, bit] : adj[v]) {
            int nm = mask | bit;
            if (dist[to][nm] == -1) {
                dist[to][nm] = d + 1;
                q.push({to, nm});
            }
        }
    }
    cout << (dist[1][FULL] != -1 && dist[1][FULL] <= T ? "Yes\n" : "No\n");
    return 0;
}
