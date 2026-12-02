// M1641 Inspectors
// Partition the factories into groups of >= 2 minimising the sum of the
// groups' TSP tour lengths. In a metric space this equals the minimum
// weight cycle cover (assignment problem): every tour is a cycle, every
// cycle is a tour of its vertices, and a 2-cycle (i, j) costs
// d(i,j) + d(j,i) = 2 d(i,j), exactly the cost of a pair tour.
// The diagonal is INF so no factory is left alone. Hungarian O(n^3).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int INF = 1e9;
    int m;
    if (!(cin >> m)) return 0;
    for (int tc = 1; tc <= m; tc++) {
        int n;
        cin >> n;
        vector<vector<int>> a(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                int d; cin >> d;
                a[i][j] = a[j][i] = d;
            }
        }
        for (int i = 1; i <= n; i++) a[i][i] = INF;
        // Hungarian algorithm (minimisation), 1-indexed, O(n^3)
        vector<int> u(n + 1, 0), v(n + 1, 0), p(n + 1, 0), way(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            p[0] = i;
            int j0 = 0;
            vector<int> minv(n + 1, INF), used(n + 1, 0);
            do {
                used[j0] = 1;
                int i0 = p[j0], delta = INF, j1 = -1;
                for (int j = 1; j <= n; j++) if (!used[j]) {
                    int cur = a[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
                for (int j = 0; j <= n; j++) {
                    if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                    else minv[j] -= delta;
                }
                j0 = j1;
            } while (p[j0] != 0);
            do {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }
        long long ans = 0;
        for (int j = 1; j <= n; j++) if (p[j]) ans += a[p[j]][j];
        cout << "Case " << tc << ": " << ans << "\n";
    }
    return 0;
}
