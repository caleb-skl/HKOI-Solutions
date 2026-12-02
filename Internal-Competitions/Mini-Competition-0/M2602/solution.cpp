// M2602 Perfect Collage
// Tile a rectangle exactly with the N <= 4 given rectangles
// (no rotation).  The collage area must equal the total
// photo area, so try every factor pair (W, H) of that area
// and run an exact-cover backtracking: fill the first empty
// cell (row-major) with the top-left corner of any unused
// photo that fits there.  Print one valid collage (special
// judge) or NO.
#include <bits/stdc++.h>
using namespace std;

int N;
int pw[4], ph[4];
int W, H;
int grid[400][400];
bool used[4];

bool dfs(int filled) {
    if (filled == W * H) return true;
    int r = -1, c = -1;
    for (int i = 0; i < H && r < 0; i++)
        for (int j = 0; j < W; j++)
            if (grid[i][j] == 0) { r = i; c = j; break; }
    for (int p = 0; p < N; p++) {
        if (used[p]) continue;
        if (c + pw[p] > W || r + ph[p] > H) continue;
        bool ok = true;
        for (int i = r; i < r + ph[p] && ok; i++)
            for (int j = c; j < c + pw[p]; j++)
                if (grid[i][j] != 0) { ok = false; break; }
        if (!ok) continue;
        used[p] = true;
        for (int i = r; i < r + ph[p]; i++)
            for (int j = c; j < c + pw[p]; j++) grid[i][j] = p + 1;
        if (dfs(filled + pw[p] * ph[p])) return true;
        used[p] = false;
        for (int i = r; i < r + ph[p]; i++)
            for (int j = c; j < c + pw[p]; j++) grid[i][j] = 0;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> N)) return 0;
    int area = 0, maxW = 0, maxH = 0;
    for (int i = 0; i < N; i++) {
        cin >> pw[i] >> ph[i];
        area += pw[i] * ph[i];
        maxW = max(maxW, pw[i]);
        maxH = max(maxH, ph[i]);
    }
    for (int w = 1; w * w <= area * 4 && w <= area; w++) {
        if (area % w != 0) continue;
        for (int candW : {w, area / w}) {
            int candH = area / candW;
            if (candW < maxW || candH < maxH) continue;
            W = candW; H = candH;
            memset(grid, 0, sizeof(grid));
            memset(used, 0, sizeof(used));
            if (dfs(0)) {
                cout << "YES\n" << W << ' ' << H << "\n";
                for (int i = 0; i < H; i++) {
                    for (int j = 0; j < W; j++) cout << grid[i][j];
                    cout << "\n";
                }
                return 0;
            }
        }
    }
    cout << "NO\n";
    return 0;
}
