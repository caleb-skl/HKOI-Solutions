#include <bits/stdc++.h>
using namespace std;

// NP1511: the Siamese construction exactly as the statement
// describes it: 1 goes in the middle of the first row; each
// next number goes one step up and one step right (wrapping
// around both edges), except when that cell is taken — which
// covers the top-right corner case — it goes directly below
// the previous number.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("magic.in", "r", stdin)) return 0;
    if (!freopen("magic.out", "w", stdout)) return 0;
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> a(N, vector<int>(N, 0));
    int r = 0, c = N / 2;
    a[r][c] = 1;
    for (int k = 2; k <= N * N; k++) {
        int nr = (r - 1 + N) % N, nc = (c + 1) % N;
        if (a[nr][nc] != 0) {
            nr = (r + 1) % N;
            nc = c;
        }
        a[nr][nc] = k;
        r = nr;
        c = nc;
    }
    string out;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (j) out.push_back(' ');
            out.append(to_string(a[i][j]));
        }
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
