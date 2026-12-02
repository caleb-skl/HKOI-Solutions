#include <bits/stdc++.h>
using namespace std;

// NP1512: the game ends after as many rounds as the length
// of the shortest directed cycle in the functional graph
// i -> T_i: a pupil's birthday returns to them exactly after
// one traversal of their cycle, and pupils off a cycle never
// hear their own birthday. Eliminate nodes by indegree
// (topological order); the nodes that remain form the
// cycles, whose lengths are measured by walking.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("message.in", "r", stdin)) return 0;
    if (!freopen("message.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<int> T(n + 1), indeg(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> T[i];
        indeg[T[i]]++;
    }
    queue<int> qq;
    vector<char> removed(n + 1, 0);
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) qq.push(i);
    while (!qq.empty()) {
        int u = qq.front(); qq.pop();
        removed[u] = 1;
        int v = T[u];
        if (--indeg[v] == 0) qq.push(v);
    }
    vector<char> seen(n + 1, 0);
    int ans = n;
    for (int i = 1; i <= n; i++) {
        if (removed[i] || seen[i]) continue;
        int len = 0, u = i;
        while (!seen[u]) {
            seen[u] = 1;
            u = T[u];
            len++;
        }
        ans = min(ans, len);
    }
    cout << ans << "\n";
    return 0;
}
