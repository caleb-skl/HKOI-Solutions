// M23BJ Just a Math Puzzle
// Fill an N x M grid with non-negative integers with given row
// sums R_i and column sums C_j. With no per-cell cap, a filling
// exists iff the totals agree: sum R_i = sum C_j. The greedy
// northwest-corner fill A[i][j] = min(remaining R_i, remaining
// C_j) then always succeeds: at the start of row i the remaining
// column total equals the remaining row total, which is at least
// R_i, so the row can be fully distributed, and inductively all
// remainders reach zero together.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> R(N), C(M);
    long long sumR = 0, sumC = 0;
    for (int i = 0; i < N; i++) { cin >> R[i]; sumR += R[i]; }
    for (int j = 0; j < M; j++) { cin >> C[j]; sumC += C[j]; }
    if (sumR != sumC) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    vector<long long> colRem = C;
    string out;
    out.reserve(1 << 20);
    for (int i = 0; i < N; i++) {
        long long rowRem = R[i];
        for (int j = 0; j < M; j++) {
            long long a = min(rowRem, colRem[j]);
            rowRem -= a;
            colRem[j] -= a;
            out += to_string(a);
            out += (j + 1 == M ? '\n' : ' ');
        }
    }
    cout << out;
    return 0;
}
