// M223D Drop the Package
// The package falls past boards 1..N at column C; board i must
// be shifted so its hole [L_i, R_i] covers C when the package
// arrives at time T_i = t_1 + ... + t_i. Board i's cheapest
// feasible shift has size d_i = 0 if L_i <= C <= R_i, else the
// distance from C to the interval; any other feasible shift is
// larger, costs more energy and needs more moves, so an optimal
// schedule uses exactly d_i unit moves for board i. One board
// can be moved per second, so the moves for boards 1..i (each
// due by T_i) are schedulable iff the cumulative condition
// d_1 + ... + d_i <= T_i holds for every i (earliest deadline
// first). The minimum energy is then the sum of the d_i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M, C;
    if (!(cin >> N >> M >> C)) return 0;
    vector<long long> t(N);
    for (int i = 0; i < N; i++) cin >> t[i];
    long long moves = 0, elapsed = 0;
    for (int i = 0; i < N; i++) {
        long long L, R;
        cin >> L >> R;
        long long d = 0;
        if (C < L) d = L - C;
        else if (C > R) d = C - R;
        moves += d;
        elapsed += t[i];
        if (moves > elapsed) {
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n" << moves << "\n";
    return 0;
}
