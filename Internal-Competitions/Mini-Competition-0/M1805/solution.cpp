// M1805 Heart Shaper
// The heart outline for parameter n (width 4n+1, height
// 3n+1, 8n pixels) lies on six diagonal segments: the two
// "^"s (rows 0..n) use anti-diagonals r+c = n and 3n and
// main diagonals c-r = n and 3n; the "v" (rows n..3n)
// uses c-r = -n and r+c = 5n.  With prefix sums along
// both diagonal directions, the number of grid 1s covered
// by any placement is O(1): sum the six segments and
// subtract the six joint pixels counted twice.  The
// answer is totalOnes + 8n - 2 * maxCovered.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C, n;
    if (!(cin >> R >> C >> n)) return 0;
    vector<string> g(R);
    for (auto& row : g) cin >> row;
    // prefix sums along main diagonals (down-right) and anti-diagonals (down-left)
    vector<vector<int>> M(R, vector<int>(C, 0)), A(R, vector<int>(C, 0));
    long long totalOnes = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            int v = (g[i][j] == '1');
            totalOnes += v;
            M[i][j] = v + (i > 0 && j > 0 ? M[i - 1][j - 1] : 0);
            A[i][j] = v + (i > 0 && j + 1 < C ? A[i - 1][j + 1] : 0);
        }
    auto mainSum = [&](int i1, int j1, int i2, int j2) {
        // cells (i1,j1)..(i2,j2) along a main diagonal, i1 <= i2
        int s = M[i2][j2];
        if (i1 > 0 && j1 > 0) s -= M[i1 - 1][j1 - 1];
        return s;
    };
    auto antiSum = [&](int i1, int j1, int i2, int j2) {
        // cells (i1,j1)..(i2,j2) along an anti-diagonal, i1 <= i2 (j decreases)
        int s = A[i2][j2];
        if (i1 > 0 && j1 + 1 < C) s -= A[i1 - 1][j1 + 1];
        return s;
    };
    int H = 3 * n + 1, W = 4 * n + 1;
    int best = 0;
    for (int dr = 0; dr + H <= R; dr++)
        for (int dc = 0; dc + W <= C; dc++) {
            int cov = 0;
            // ^ arms, rows dr .. dr+n
            cov += antiSum(dr, dc + n, dr + n, dc);            // left ^, left arm
            cov += mainSum(dr, dc + n, dr + n, dc + 2 * n);    // left ^, right arm
            cov += antiSum(dr, dc + 3 * n, dr + n, dc + 2 * n);// right ^, left arm
            cov += mainSum(dr, dc + 3 * n, dr + n, dc + 4 * n);// right ^, right arm
            // v arms, rows dr+n .. dr+3n
            cov += mainSum(dr + n, dc, dr + 3 * n, dc + 2 * n);     // v, left arm
            cov += antiSum(dr + n, dc + 4 * n, dr + 3 * n, dc + 2 * n); // v, right arm
            // joints counted twice
            const int joints[6][2] = {{0, n}, {0, 3 * n}, {n, 0}, {n, 4 * n}, {n, 2 * n}, {3 * n, 2 * n}};
            for (auto& jt : joints)
                if (g[dr + jt[0]][dc + jt[1]] == '1') cov -= 1;
            best = max(best, cov);
        }
    cout << (totalOnes + 8LL * n - 2LL * best) << "\n";
    return 0;
}
