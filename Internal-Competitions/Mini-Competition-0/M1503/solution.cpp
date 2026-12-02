// M1503 Valentine Going Home
// Legal moves follow edges towards strictly larger
// distance from the origin, so ordering stops by squared
// origin distance gives a DAG.  Longest path in the DAG
// from stop 1: dp[v] = max over legal edges (u, v) of
// dp[u] + euclid(u, v); unreachable -> -1.
// Squared distances can reach ~2*(2^31)^2, so compare
// with __int128 and take lengths in long double.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> X(N), Y(N);
    vector<__int128> rad2(N);
    for (int i = 0; i < N; i++) {
        cin >> X[i] >> Y[i];
        rad2[i] = (__int128)X[i] * X[i] + (__int128)Y[i] * Y[i];
    }
    vector<vector<pair<int, long double>>> adj(N);
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        __int128 dx = (__int128)X[a] - X[b];
        __int128 dy = (__int128)Y[a] - Y[b];
        long double w = sqrt((long double)(dx * dx + dy * dy));
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return rad2[a] < rad2[b]; });
    const long double NEG = -1;
    vector<long double> dp(N, NEG);
    dp[0] = 0;
    for (int u : order) {
        if (dp[u] < 0) continue;
        for (auto [v, w] : adj[u]) {
            if (rad2[v] > rad2[u]) dp[v] = max(dp[v], dp[u] + w);
        }
    }
    if (N == 1) {
        cout << "0\n";
    } else if (dp[N - 1] < 0) {
        cout << "-1\n";
    } else {
        cout.setf(ios::fixed);
        cout << setprecision(10) << (double)dp[N - 1] << "\n";
    }
    return 0;
}
