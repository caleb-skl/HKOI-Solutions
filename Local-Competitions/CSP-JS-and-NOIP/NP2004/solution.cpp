#include <bits/stdc++.h>
using namespace std;
const long long NEG = (long long)-4e18;

// NP2004: never moving left, the path meets each column in a
// single monotone vertical run. Column DP with two states per
// cell: 0 = the run in this column is traversed downwards and
// ends at this cell, 1 = traversed upwards and ends here.
// Entering a column from the left can start either state.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<long long>> a(n + 2, vector<long long>(m + 2));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) cin >> a[i][j];
    vector<long long> dp0(n + 2, NEG), dp1(n + 2, NEG), nd0(n + 2), nd1(n + 2);
    // column 1: only a downward run from (1, 1)
    long long run = 0;
    for (int i = 1; i <= n; i++) {
        run += a[i][1];
        dp0[i] = run;
    }
    dp1[1] = a[1][1];
    for (int j = 2; j <= m; j++) {
        // downward state: enter from the left, or continue down
        for (int i = 1; i <= n; i++) {
            long long enter = max(dp0[i], dp1[i]);
            long long cont = (i > 1 ? nd0[i - 1] : NEG);
            nd0[i] = max(enter, cont) + a[i][j];
        }
        // upward state: enter from the left, or continue up
        for (int i = n; i >= 1; i--) {
            long long enter = max(dp0[i], dp1[i]);
            long long cont = (i < n ? nd1[i + 1] : NEG);
            nd1[i] = max(enter, cont) + a[i][j];
        }
        dp0.swap(nd0);
        dp1.swap(nd1);
    }
    cout << max(dp0[n], dp1[n]) << "\n";
    return 0;
}
