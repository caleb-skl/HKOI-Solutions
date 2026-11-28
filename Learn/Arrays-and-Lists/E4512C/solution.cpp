#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<vector<int>> grid(H, vector<int>(W));
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            cin >> grid[r][c];
        }
    }
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (c > 0) cout << ' ';
            cout << grid[r][c];
        }
        cout << '\n';
    }
    return 0;
}
