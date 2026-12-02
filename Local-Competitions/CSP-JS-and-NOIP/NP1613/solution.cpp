#include <bits/stdc++.h>
using namespace std;

// NP1613: Floyd-Warshall for all-pairs distances among the
// v <= 300 rooms, then DP over periods: dp0[j] / dp1[j] =
// minimum expected travel cost up to the previous period
// using j applications, with the previous period not applied
// / applied. Transitions add the expected leg cost, mixing
// the two possible rooms of each endpoint by the success
// probabilities. Answer: min over j <= m.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("classroom.in", "r", stdin)) return 0;
    if (!freopen("classroom.out", "w", stdout)) return 0;
    int n, m, v, e;
    if (!(cin >> n >> m >> v >> e)) return 0;
    vector<int> c(n + 1), d(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 1; i <= n; i++) cin >> d[i];
    vector<double> k(n + 1);
    for (int i = 1; i <= n; i++) cin >> k[i];
    const int INF = 1e9;
    vector<vector<int>> dist(v + 1, vector<int>(v + 1, INF));
    for (int i = 1; i <= v; i++) dist[i][i] = 0;
    for (int i = 0; i < e; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        dist[a][b] = dist[b][a] = min(dist[a][b], w);
    }
    for (int mid = 1; mid <= v; mid++)
        for (int i = 1; i <= v; i++)
            for (int j = 1; j <= v; j++)
                if (dist[i][mid] + dist[mid][j] < dist[i][j])
                    dist[i][j] = dist[i][mid] + dist[mid][j];
    m = min(m, n);
    const double DINF = 1e100;
    vector<double> dp0(m + 1, DINF), dp1(m + 1, DINF);
    dp0[0] = 0;
    if (m >= 1) dp1[1] = 0;  // applying in period 1 costs no travel
    for (int i = 2; i <= n; i++) {
        vector<double> ndp0(m + 1, DINF), ndp1(m + 1, DINF);
        double cc = dist[c[i - 1]][c[i]];
        double cd = dist[c[i - 1]][d[i]];
        double dc = dist[d[i - 1]][c[i]];
        double dd = dist[d[i - 1]][d[i]];
        double kp = k[i - 1], kc = k[i];
        for (int j = 0; j <= m; j++) {
            if (dp0[j] < DINF / 2) ndp0[j] = min(ndp0[j], dp0[j] + cc);
            if (dp1[j] < DINF / 2) ndp0[j] = min(ndp0[j], dp1[j] + (1 - kp) * cc + kp * dc);
            if (j >= 1) {
                if (dp0[j - 1] < DINF / 2)
                    ndp1[j] = min(ndp1[j], dp0[j - 1] + (1 - kc) * cc + kc * cd);
                if (dp1[j - 1] < DINF / 2)
                    ndp1[j] = min(ndp1[j], dp1[j - 1] + (1 - kp) * (1 - kc) * cc + (1 - kp) * kc * cd + kp * (1 - kc) * dc + kp * kc * dd);
            }
        }
        dp0.swap(ndp0);
        dp1.swap(ndp1);
    }
    double ans = DINF;
    for (int j = 0; j <= m; j++) ans = min({ans, dp0[j], dp1[j]});
    cout.setf(ios::fixed);
    cout << setprecision(2) << ans + 1e-9 << "\n";
    return 0;
}
