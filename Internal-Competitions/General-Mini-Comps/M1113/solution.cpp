// M1113 Grid Cipher
// The key gives N*M-1 relative moves; following them from the
// starting cell visits every cell exactly once and reads off the
// deciphered string.  The statement never names the starting cell,
// but it is forced by the moves themselves: with prefix sums
// P_0 = (0,0), P_t = sum of the first t moves, the visited cells
// are start + P_t, and since every grid cell is visited, the
// smallest visited row must be 0 and the smallest visited column
// must be 0, i.e. start = (-min prefix row, -min prefix column).
// (Sample check: this gives row 2, column 1 -- the 'H' -- and the
// walk reads HKOI.IS.EASY.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> grid(N);
    for (int i = 0; i < N; i++) cin >> grid[i];
    int total = N * M;
    vector<int> pr(total, 0), pc(total, 0); // prefix sums, index = step
    int minR = 0, minC = 0;
    for (int t = 1; t < total; t++) {
        int dr, dc;
        cin >> dr >> dc;
        pr[t] = pr[t - 1] + dr;
        pc[t] = pc[t - 1] + dc;
        minR = min(minR, pr[t]);
        minC = min(minC, pc[t]);
    }
    int sr = -minR, sc = -minC;
    string out;
    out.reserve(total);
    for (int t = 0; t < total; t++) {
        out.push_back(grid[sr + pr[t]][sc + pc[t]]);
    }
    cout << out << "\n";
    return 0;
}
