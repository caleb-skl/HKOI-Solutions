#include <bits/stdc++.h>
using namespace std;
// M19A2 Leave the Campus: hex digit per cell encodes walls
// (bits: 1 = left, 2 = top, 4 = right, 8 = bottom). BFS shortest
// path from (0,0) to (H-1, W-1), wrapped in the entry/exit moves of
// the live-last statement variant (START/END outside the grid; any
// valid walk of at most 100 steps is accepted).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int H, W;
  if (!(cin >> H >> W)) return 0;
  vector<string> g(H);
  for (int i = 0; i < H; i++) cin >> g[i];
  auto wall = [&](int r, int c, int bit) {
    int v = isdigit(g[r][c]) ? g[r][c] - '0' : g[r][c] - 'A' + 10;
    return (v & bit) != 0;
  };
  vector<string> prev(H, string(W, 0));
  vector<vector<int>> dist(H, vector<int>(W, -1));
  queue<pair<int, int>> q;
  dist[0][0] = 0;
  q.push({0, 0});
  const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
  const int bit[4] = {2, 8, 1, 4};       // wall bit on current cell
  const int obit[4] = {8, 2, 4, 1};      // matching wall bit on neighbour
  const char mc[4] = {'U', 'D', 'L', 'R'};
  while (!q.empty()) {
    auto [r, c] = q.front(); q.pop();
    if (r == H - 1 && c == W - 1) break;
    for (int d = 0; d < 4; d++) {
      int nr = r + dr[d], nc = c + dc[d];
      if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
      if (dist[nr][nc] != -1) continue;
      if (wall(r, c, bit[d]) || wall(nr, nc, obit[d])) continue;
      dist[nr][nc] = dist[r][c] + 1;
      prev[nr][nc] = mc[d];
      q.push({nr, nc});
    }
  }
  string path;
  int r = H - 1, c = W - 1;
  while (r != 0 || c != 0) {
    char m = prev[r][c];
    path.push_back(m);
    if (m == 'U') r++; else if (m == 'D') r--; else if (m == 'L') c++; else c--;
  }
  reverse(path.begin(), path.end());
  // Live-last statement variant: START is outside the grid, left of
  // (0,0), and END is outside, right of (H-1, W-1); the statement
  // guarantees no walls next to START/END, so the walk is R + path + R.
  cout << 'R' << path << 'R' << "\n";
  return 0;
}
