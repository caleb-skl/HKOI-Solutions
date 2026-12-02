#include <bits/stdc++.h>
using namespace std;

// NP1621: build Pascal's triangle modulo k up to 2000, mark
// the entries divisible by k, and take a 2D prefix sum over
// the (i, j) grid (cells with j > i are zero). Each query
// (n, m) is then the rectangle sum over i <= n, j <= m,
// which counts exactly the pairs with j <= min(i, m).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("problem.in", "r", stdin)) return 0;
    if (!freopen("problem.out", "w", stdout)) return 0;
    int t, k;
    if (!(cin >> t >> k)) return 0;
    vector<pair<int, int>> qs(t);
    int nmax = 0;
    for (int i = 0; i < t; i++) {
        cin >> qs[i].first >> qs[i].second;
        nmax = max(nmax, qs[i].first);
    }
    const int N = nmax;
    vector<vector<int>> C(N + 1, vector<int>(N + 1, 0));
    vector<vector<int>> pref(N + 1, vector<int>(N + 1, 0));
    for (int i = 0; i <= N; i++) {
        C[i][0] = C[i][i] = 1 % k;
        for (int j = 1; j < i; j++) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % k;
        }
    }
    for (int i = 0; i <= N; i++) {
        int rowsum = 0;
        for (int j = 0; j <= N; j++) {
            if (j <= i && C[i][j] == 0) rowsum++;
            pref[i][j] = rowsum + (i ? pref[i - 1][j] : 0);
        }
    }
    string out;
    for (auto &qr : qs) {
        int n = qr.first, mm = min(qr.second, N);
        out.append(to_string(pref[n][mm]));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
