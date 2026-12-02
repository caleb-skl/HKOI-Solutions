// M1936 How Bad Is The Typo?
// The keyboard rows are staggered (each row indented further
// right), forming a triangular lattice. Giving a key axial
// coordinates (q, r) = (index within its row, row), the six
// neighbours differ by (+-1, 0), (0, +-1), (-1, +1), (+1, -1),
// so the distance is the axial hex distance
// (|dq| + |dr| + |dq + dr|) / 2. This reproduces the printed
// examples dist(w, s) = 1, dist(t, z) = 4, dist(y, j) = 2 and
// all three samples. The typo index is the sum over positions.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1, s2;
    if (!(cin >> s1 >> s2)) return 0;
    const string rows[3] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
    int Q[26], R[26];
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < (int)rows[r].size(); c++) {
            Q[rows[r][c] - 'a'] = c;
            R[rows[r][c] - 'a'] = r;
        }
    long long ans = 0;
    for (size_t i = 0; i < s1.size(); i++) {
        int a = s1[i] - 'a', b = s2[i] - 'a';
        int dq = Q[a] - Q[b], dr = R[a] - R[b];
        ans += (abs(dq) + abs(dr) + abs(dq + dr)) / 2;
    }
    cout << ans << "\n";
    return 0;
}
