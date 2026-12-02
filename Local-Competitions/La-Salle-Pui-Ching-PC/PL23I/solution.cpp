#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> x(N), y(N);
    for (int i = 0; i < N; i++) cin >> x[i] >> y[i];
    // doubled triangle area (positive: vertices are CCW, polygon convex)
    auto area2 = [&](int i, int j, int k) -> long long {
        return llabs((x[j] - x[i]) * (y[k] - y[i]) - (x[k] - x[i]) * (y[j] - y[i]));
    };
    const long double INF = 1e300L;
    vector<vector<long double>> dp(N, vector<long double>(N, 0.0L));
    for (int len = 3; len <= N; len++) {
        for (int i = 0; i + len - 1 < N; i++) {
            int j = i + len - 1;
            long double best = INF;
            for (int k = i + 1; k < j; k++) {
                long double cur = dp[i][k] + dp[k][j];
                long double A = (long double)area2(i, k, j);
                cur += A * A;
                if (cur < best) best = cur;
            }
            dp[i][j] = best;
        }
    }
    long double totalA = 0; // doubled area of the whole polygon
    for (int i = 1; i + 1 < N; i++) totalA += (long double)area2(0, i, i + 1);
    long double m = N - 2; // number of triangles
    // variance of s_i = A_i / 2 with fixed mean totalA / (2m):
    // var = sum(A_i^2) / (4m) - (totalA / (2m))^2
    long double var = dp[0][N - 1] / (4.0L * m) - (totalA / (2.0L * m)) * (totalA / (2.0L * m));
    if (var < 0 && var > -1e-12L) var = 0;
    cout.setf(ios::fixed);
    cout << setprecision(10) << (double)var << "\n";
    return 0;
}
