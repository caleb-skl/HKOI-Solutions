#include <bits/stdc++.h>
using namespace std;

// PL25L: pad the row with two mine-free sentinel cells (0 and
// N + 1) so every real digit cell has two neighbours. Forward
// and backward DP over states (mine[i-1], mine[i]); a digit
// cell i forces mine[i] = 0 and, once mine[i+1] is chosen,
// requires mine[i-1] + mine[i+1] == digit. A '?' cell is
// guaranteed safe iff no feasible forward/backward pair of
// states puts a mine on it.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string s;
    if (!(cin >> N)) return 0;
    cin >> s;
    // cells 1..N from s; 0 and N + 1 are sentinels
    auto isDigit = [&](int i) { return i >= 1 && i <= N && s[i - 1] != '?'; };
    auto digit = [&](int i) { return s[i - 1] - '0'; };
    auto mineAllowed = [&](int i, int mv) {
        if (mv == 0) return true;
        if (i == 0 || i == N + 1) return false;   // sentinel
        return !isDigit(i);                        // opened cells are mine-free
    };
    // fwd[i][p][c]: cells up to i assigned, mine[i-1] = p,
    // mine[i] = c, all digit constraints at cells < i satisfied.
    // bwd[i][c][n]: cells from i assigned, mine[i] = c,
    // mine[i+1] = n, all digit constraints at cells > i satisfied.
    vector<array<array<char, 2>, 2>> fwd(N + 2), bwd(N + 2);
    for (auto &a : fwd) a = {};
    for (auto &a : bwd) a = {};
    for (int c = 0; c <= 1; c++)
        if (mineAllowed(1, c)) fwd[1][0][c] = 1;  // mine[0] = 0 (sentinel)
    for (int i = 1; i <= N; i++) {
        for (int p = 0; p <= 1; p++) for (int c = 0; c <= 1; c++) if (fwd[i][p][c]) {
            for (int nx = 0; nx <= 1; nx++) {
                if (!mineAllowed(i + 1, nx)) continue;
                if (isDigit(i) && p + nx != digit(i)) continue;
                fwd[i + 1][c][nx] = 1;
            }
        }
    }
    for (int c = 0; c <= 1; c++)
        if (mineAllowed(N, c)) bwd[N][c][0] = 1;  // mine[N + 1] = 0 (sentinel)
    for (int i = N; i >= 1; i--) {
        for (int c = 0; c <= 1; c++) for (int nx = 0; nx <= 1; nx++) if (bwd[i][c][nx]) {
            for (int p = 0; p <= 1; p++) {
                if (!mineAllowed(i - 1, p)) continue;
                if (isDigit(i) && p + nx != digit(i)) continue;
                bwd[i - 1][p][c] = 1;
            }
        }
    }
    long long ans = 0;
    for (int j = 1; j <= N; j++) {
        if (s[j - 1] != '?') continue;
        bool canMine = false;
        for (int p = 0; p <= 1 && !canMine; p++)
            for (int nx = 0; nx <= 1 && !canMine; nx++)
                if (fwd[j][p][1] && bwd[j][1][nx]) canMine = true;
        if (!canMine) ans++;
    }
    cout << ans << "\n";
    return 0;
}
