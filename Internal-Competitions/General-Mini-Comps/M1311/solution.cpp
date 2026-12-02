// M1311 Dokodemo Door
// Every road takes 1 hour to walk; teleporting across a road takes
// 0 hours and each road may be teleported on at most once. On any
// route with L roads, if the total walking time must be at most C
// hours, at least L - C of the roads must be teleported, and
// teleporting exactly L - C of them (walking the other C) achieves
// it. So the minimum number of teleports is max(0, D - C), where D
// is the fewest roads on any route from 1 to N (plain BFS); -1 if N
// is unreachable. (The statement says "in C hours"; this is the
// standard "within C hours" reading.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long C;
    if (!(cin >> N >> M >> C)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        if (a < 1 || a > N || b < 1 || b > N) continue;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> dist(N + 1, -1);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        if (v == N) break;
        for (int to : adj[v]) {
            if (dist[to] == -1) {
                dist[to] = dist[v] + 1;
                q.push(to);
            }
        }
    }
    if (dist[N] == -1) {
        cout << -1 << "\n";
    } else {
        long long ans = (long long)dist[N] - C;
        if (ans < 0) ans = 0;
        cout << ans << "\n";
    }
    return 0;
}
