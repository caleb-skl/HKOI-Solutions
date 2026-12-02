#include <bits/stdc++.h>
using namespace std;

// NP1404: enumerate the chosen row set R (transposing first
// if that makes the row enumeration smaller; the score is
// transpose-symmetric). For fixed R, each column j has a
// vertical cost colCost[j] = sum of |a[p][j] - a[q][j]| over
// consecutive chosen rows p, q, and each ordered column
// pair (s, t) has a horizontal cost pairCost[s][t] = sum of
// |a[i][s] - a[i][t]| over i in R. Choosing the c columns is
// then a DP over columns in order:
// dp[t][j] = colCost[j] + min over s < j of
//            dp[t-1][s] + pairCost[s][j].
// Total O(C(n, r) * m^2 * c), at most about 2.6e7.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("submatrix.in", "r", stdin)) return 0;
    if (!freopen("submatrix.out", "w", stdout)) return 0;
    int n, m, r, c;
    if (!(cin >> n >> m >> r >> c)) return 0;
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> a[i][j];
    auto binom = [](int N, int K) {
        if (K < 0 || K > N) return (long long)4e18;
        long long res = 1;
        for (int i = 0; i < K; i++) res = res * (N - i) / (i + 1);
        return res;
    };
    if (binom(m, c) < binom(n, r)) {
        // transpose so the enumerated side is the smaller one
        vector<vector<int>> b(m, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) b[j][i] = a[i][j];
        a.swap(b);
        swap(n, m);
        swap(r, c);
    }
    const long long INF = (long long)4e12;
    long long answer = INF;
    vector<int> rows;
    vector<int> idx(r);
    iota(idx.begin(), idx.end(), 0);
    vector<long long> colCost(m);
    static long long pairCost[16][16];
    vector<vector<long long>> dp(c + 1, vector<long long>(m));
    function<void(int, int)> gen = [&](int start, int depth) {
        if (depth == r) {
            // rows[] holds the chosen row indices, increasing
            for (int j = 0; j < m; j++) {
                long long s = 0;
                for (int t = 1; t < r; t++) s += llabs((long long)a[rows[t]][j] - a[rows[t - 1]][j]);
                colCost[j] = s;
            }
            for (int s = 0; s < m; s++) {
                for (int t = 0; t < m; t++) {
                    long long sm = 0;
                    for (int i : rows) sm += llabs((long long)a[i][s] - a[i][t]);
                    pairCost[s][t] = sm;
                }
            }
            for (int j = 0; j < m; j++) dp[1][j] = colCost[j];
            for (int t = 2; t <= c; t++) {
                for (int j = 0; j < m; j++) {
                    long long best = INF;
                    for (int s = 0; s < j; s++) {
                        if (dp[t - 1][s] < INF) best = min(best, dp[t - 1][s] + pairCost[s][j]);
                    }
                    dp[t][j] = best < INF ? best + colCost[j] : INF;
                }
            }
            long long best = INF;
            if (c == 1) {
                for (int j = 0; j < m; j++) best = min(best, colCost[j]);
            } else {
                for (int j = 0; j < m; j++) best = min(best, dp[c][j]);
            }
            answer = min(answer, best);
            return;
        }
        for (int i = start; i <= n - (r - depth); i++) {
            rows.push_back(i);
            gen(i + 1, depth + 1);
            rows.pop_back();
        }
    };
    gen(0, 0);
    cout << answer << "\n";
    return 0;
}
