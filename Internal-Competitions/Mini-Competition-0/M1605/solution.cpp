// M1605 Valentine Gift Box
// A box is an odd-sized rectangle (both sides >= 5) whose
// border and central cross are '#' and whose interior is
// otherwise '.'.  For every '#' cell as a candidate centre,
// bound the half-height/half-width by the vertical and
// horizontal '#' runs through it, then test each (a, b)
// in O(1): top/bottom rows and side columns fully '#' via
// run lengths, and the four interior quadrants free of '#'
// via a 2D prefix sum.  Answer is the largest area found.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    // run lengths of '#' ending at / starting at each cell
    vector<vector<int>> leftRun(N, vector<int>(M, 0)), rightRun(N, vector<int>(M, 0)),
        upRun(N, vector<int>(M, 0)), downRun(N, vector<int>(M, 0));
    vector<vector<int>> pref(N + 1, vector<int>(M + 1, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int v = (g[i][j] == '#') ? 1 : 0;
            pref[i + 1][j + 1] = pref[i][j + 1] + pref[i + 1][j] - pref[i][j] + v;
            if (v) {
                leftRun[i][j] = (j ? leftRun[i][j - 1] : 0) + 1;
                upRun[i][j] = (i ? upRun[i - 1][j] : 0) + 1;
            }
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        for (int j = M - 1; j >= 0; j--) {
            if (g[i][j] == '#') {
                rightRun[i][j] = (j + 1 < M ? rightRun[i][j + 1] : 0) + 1;
                downRun[i][j] = (i + 1 < N ? downRun[i + 1][j] : 0) + 1;
            }
        }
    }
    auto rectSum = [&](int r1, int c1, int r2, int c2) -> int {
        // inclusive bounds; 0 if empty
        if (r1 > r2 || c1 > c2) return 0;
        return pref[r2 + 1][c2 + 1] - pref[r1][c2 + 1] - pref[r2 + 1][c1] + pref[r1][c1];
    };
    int best = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            if (g[r][c] != '#') continue;
            int amax = min(upRun[r][c], downRun[r][c]) - 1;
            int bmax = min(leftRun[r][c], rightRun[r][c]) - 1;
            if (amax < 2 || bmax < 2) continue;
            for (int a = 2; a <= amax; a++) {
                int top = r - a, bot = r + a;
                for (int b = 2; b <= bmax; b++) {
                    int area = (2 * a + 1) * (2 * b + 1);
                    if (area <= best) continue;
                    int L = c - b, R = c + b;
                    // top and bottom rows fully '#' across [L, R]
                    if (leftRun[top][R] < 2 * b + 1 || rightRun[top][L] < 2 * b + 1) continue;
                    if (leftRun[bot][R] < 2 * b + 1 || rightRun[bot][L] < 2 * b + 1) continue;
                    // side columns fully '#' across [top, bot]
                    if (upRun[bot][L] < 2 * a + 1 || downRun[top][L] < 2 * a + 1) continue;
                    if (upRun[bot][R] < 2 * a + 1 || downRun[top][R] < 2 * a + 1) continue;
                    // interior quadrants (excluding the cross) free of '#'
                    if (rectSum(top + 1, L + 1, r - 1, c - 1)) continue;
                    if (rectSum(top + 1, c + 1, r - 1, R - 1)) continue;
                    if (rectSum(r + 1, L + 1, bot - 1, c - 1)) continue;
                    if (rectSum(r + 1, c + 1, bot - 1, R - 1)) continue;
                    best = area;
                }
            }
        }
    }
    cout << best << "\n";
    return 0;
}
