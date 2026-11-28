#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> grid(H);
    for (int r = 0; r < H; ++r) cin >> grid[r];
    int R, C;
    cin >> R >> C;
    cout << grid[R - 1][C - 1] << '\n';
    return 0;
}
