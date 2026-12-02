// M0651 Largest Palindromic Square
// A palindromic square is invariant under the whole dihedral
// group of the square (reads the same from every side, after
// 90-degree rotation and after reflection).  That is
// equivalent to: every row of the square is a palindrome AND
// the square equals its own transpose -- the two non-examples
// in the statement have all rows and columns palindromic but
// are not transpose-symmetric.
// Both conditions are made O(1) per candidate square:
//  - rowPref[i][c][L]: how many of the first i rows have a
//    palindromic segment in columns [c, c+L);
//  - for each diagonal offset d = r - c, a 2D prefix sum over
//    cells (u, v) of "g[u][v] != g[v + d][u - d]" (the
//    transpose partner of (u, v) inside a square whose corner
//    has offset d).  N <= 200, so trying L from N down and
//    returning the first hit is cheap.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];

    // palRow[i][l][r]: row i segment [l, r] is a palindrome
    static bool palRow[200][200][200];
    for (int i = 0; i < N; i++)
        for (int l = 0; l < N; l++) palRow[i][l][l] = true;
    for (int len = 2; len <= N; len++)
        for (int i = 0; i < N; i++)
            for (int l = 0; l + len - 1 < N; l++) {
                int r = l + len - 1;
                palRow[i][l][r] = (g[i][l] == g[i][r]) && (len <= 3 || palRow[i][l + 1][r - 1]);
            }
    // rowPref[i + 1][c][L] = rowPref[i][c][L] + palRow[i][c][c + L - 1]
    static short rowPref[201][200][201];
    for (int i = 0; i < N; i++)
        for (int c = 0; c < N; c++)
            for (int L = 1; L + c <= N; L++)
                rowPref[i + 1][c][L] = rowPref[i][c][L] + (palRow[i][c][c + L - 1] ? 1 : 0);

    // diagPref[d + N][u][v]: prefix counts of transpose
    // mismatches for squares with corner offset d = r - c.
    // (int, not short: a prefix count can reach 200*200 = 40000.)
    static int diagPref[400][201][201];
    for (int d = -(N - 1); d <= N - 1; d++) {
        auto& P = diagPref[d + N];
        for (int u = 0; u < N; u++) {
            int rowsum = 0;
            for (int v = 0; v < N; v++) {
                int pu = v + d, pv = u - d;
                bool bad = (pu >= 0 && pu < N && pv >= 0 && pv < N) && (g[u][v] != g[pu][pv]);
                rowsum += bad ? 1 : 0;
                P[u + 1][v + 1] = P[u][v + 1] + rowsum;
            }
        }
    }
    auto rectSum = [&](const int (*P)[201], int r, int c, int L) {
        return P[r + L][c + L] - P[r][c + L] - P[r + L][c] + P[r][c];
    };

    for (int L = N; L >= 1; L--) {
        for (int r = 0; r + L <= N; r++) {
            for (int c = 0; c + L <= N; c++) {
                if (rowPref[r + L][c][L] - rowPref[r][c][L] != L) continue;
                if (rectSum(diagPref[r - c + N], r, c, L) != 0) continue;
                cout << r + 1 << ' ' << c + 1 << ' ' << L << "\n";
                return 0;
            }
        }
    }
    return 0;
}
