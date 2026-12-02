// M0421 Two Towers
// Largest pair of all-0 axis-aligned squares whose cells do
// not touch, even at a corner: the Chebyshev distance
// between the two squares must be at least 2, i.e. their row
// ranges are separated by a gap >= 2 or their column ranges
// are.  So some horizontal or vertical dividing line through
// the gap separates them.  With dpBR[i][j] = largest all-0
// square with bottom-right corner (i, j) and dpTL[i][j] =
// largest with top-left corner (i, j), prefix/suffix maxima
// over rows and columns give, for every separator position,
// the best square on each side; maximise the sum of squares
// of the two sizes.  O(N^2) for N <= 1000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) cin >> g[i];
    vector<vector<int>> br(N, vector<int>(N, 0)), tl(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (g[i][j] == '1') continue;
            int a = i ? br[i - 1][j] : 0;
            int b = j ? br[i][j - 1] : 0;
            int c = (i && j) ? br[i - 1][j - 1] : 0;
            br[i][j] = 1 + min({a, b, c});
        }
    for (int i = N - 1; i >= 0; i--)
        for (int j = N - 1; j >= 0; j--) {
            if (g[i][j] == '1') continue;
            int a = i + 1 < N ? tl[i + 1][j] : 0;
            int b = j + 1 < N ? tl[i][j + 1] : 0;
            int c = (i + 1 < N && j + 1 < N) ? tl[i + 1][j + 1] : 0;
            tl[i][j] = 1 + min({a, b, c});
        }
    vector<int> above(N, 0), below(N, 0), left(N, 0), right(N, 0);
    for (int i = 0; i < N; i++) {
        int rowBest = 0;
        for (int j = 0; j < N; j++) rowBest = max(rowBest, br[i][j]);
        above[i] = max(i ? above[i - 1] : 0, rowBest);
    }
    for (int i = N - 1; i >= 0; i--) {
        int rowBest = 0;
        for (int j = 0; j < N; j++) rowBest = max(rowBest, tl[i][j]);
        below[i] = max(i + 1 < N ? below[i + 1] : 0, rowBest);
    }
    for (int j = 0; j < N; j++) {
        int colBest = 0;
        for (int i = 0; i < N; i++) colBest = max(colBest, br[i][j]);
        left[j] = max(j ? left[j - 1] : 0, colBest);
    }
    for (int j = N - 1; j >= 0; j--) {
        int colBest = 0;
        for (int i = 0; i < N; i++) colBest = max(colBest, tl[i][j]);
        right[j] = max(j + 1 < N ? right[j + 1] : 0, colBest);
    }
    int ans = 0;
    // separator row m: squares end by row m-1 and start at row m+1
    for (int m = 1; m + 1 < N; m++) {
        int a = above[m - 1], b = below[m + 1];
        ans = max(ans, a * a + b * b);
        int c = left[m - 1], d = right[m + 1];
        ans = max(ans, c * c + d * d);
    }
    cout << ans << "\n";
    return 0;
}
