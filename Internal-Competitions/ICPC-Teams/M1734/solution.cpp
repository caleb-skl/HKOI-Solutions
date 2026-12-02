// M1734 Problem Selection
// Count M-subsets containing at least one proposal of each of
// the four levels: sum over a, b, c, d >= 1 with a+b+c+d = M
// of C(cT, a) C(cE, b) C(cM, c) C(cH, d). N <= 50, M <= 13, so
// Pascal's triangle up to 50 and a small loop suffice; the
// count fits in 64 bits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string s;
    cin >> s;
    long long cnt[256] = {};
    for (char c : s) cnt[(unsigned char)c]++;
    long long C[55][55] = {};
    for (int n = 0; n <= 50; n++) {
        C[n][0] = C[n][n] = 1;
        for (int k = 1; k < n; k++) C[n][k] = C[n - 1][k - 1] + C[n - 1][k];
    }
    long long cT = cnt['T'], cE = cnt['E'], cMd = cnt['M'], cH = cnt['H'];
    long long ans = 0;
    for (int a = 1; a <= M; a++)
        for (int b = 1; b <= M; b++)
            for (int c = 1; c <= M; c++) {
                int d = M - a - b - c;
                if (d < 1) continue;
                ans += C[cT][a] * C[cE][b] * C[cMd][c] * C[cH][d];
            }
    cout << ans << "\n";
    return 0;
}
