#include <bits/stdc++.h>
using namespace std;
// M17A8 Haskell's Challenge: a faithful re-implementation of
// Alice's Haskell program. For each i = 0..n-1, fold over the rows
// of the matrix as it stood at the start of the i-step; row j is
// replaced by orig_row_j + orig_row_j[i] * (the accumulator's
// current row i - already replaced if j > i, original if j <= i).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  if (!(cin >> n)) return 0;
  vector<vector<long long>> M(n, vector<long long>(n));
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) cin >> M[i][j];
  for (int i = 0; i < n; i++) {
    auto orig = M;
    auto acc = M;
    for (int j = 0; j < n; j++) {
      auto y = orig[j];
      auto arow = acc[i];
      for (int k = 0; k < n; k++) acc[j][k] = y[k] + y[i] * arow[k];
    }
    M = acc;
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (j) cout << ' ';
      cout << M[i][j];
    }
    cout << "\n";
  }
  return 0;
}
