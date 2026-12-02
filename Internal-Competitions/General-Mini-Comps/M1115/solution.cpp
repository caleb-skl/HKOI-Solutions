// M1115 Battleship
// Count the placements of one more ship of length K (horizontal or
// vertical, wholly inside the board) such that no cell of the new
// ship overlaps or touches -- even diagonally -- any existing
// ship's cell.  Mark every cell within Chebyshev distance 1 of an
// existing ship cell as blocked; a placement is valid iff all its
// cells are unblocked.  Row and column prefix sums over the blocked
// grid give O(1) checks per placement, O(N*M) overall.
// For K = 1 the horizontal and vertical placements of a cell are
// the same placement and are counted once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, S;
    if (!(cin >> N >> M >> S)) return 0;
    vector<vector<char>> blocked(N + 2, vector<char>(M + 2, 0));
    for (int i = 0; i < S; i++) {
        int X, Y, L;
        char dir;
        cin >> X >> Y >> L >> dir;
        for (int t = 0; t < L; t++) {
            int r = X + (dir == 'V' ? t : 0);
            int c = Y + (dir == 'H' ? t : 0);
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int rr = r + dr, cc = c + dc;
                    if (1 <= rr && rr <= N && 1 <= cc && cc <= M) blocked[rr][cc] = 1;
                }
            }
        }
    }
    int K;
    cin >> K;
    // prefix sums over blocked, 1-indexed
    vector<vector<int>> ps(N + 1, vector<int>(M + 1, 0));
    for (int r = 1; r <= N; r++) {
        int rowsum = 0;
        for (int c = 1; c <= M; c++) {
            rowsum += blocked[r][c];
            ps[r][c] = ps[r - 1][c] + rowsum;
        }
    }
    auto rectSum = [&](int r1, int c1, int r2, int c2) {
        return ps[r2][c2] - ps[r1 - 1][c2] - ps[r2][c1 - 1] + ps[r1 - 1][c1 - 1];
    };
    long long ans = 0;
    if (K == 1) {
        for (int r = 1; r <= N; r++)
            for (int c = 1; c <= M; c++)
                if (!blocked[r][c]) ans++;
    } else {
        for (int r = 1; r <= N; r++)
            for (int c = 1; c + K - 1 <= M; c++)
                if (rectSum(r, c, r, c + K - 1) == 0) ans++;
        for (int r = 1; r + K - 1 <= N; r++)
            for (int c = 1; c <= M; c++)
                if (rectSum(r, c, r + K - 1, c) == 0) ans++;
    }
    cout << ans << "\n";
    return 0;
}
