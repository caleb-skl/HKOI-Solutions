#include <bits/stdc++.h>
using namespace std;
// M21A8 -?+|? : output how many of the two positions agree between
// the two pairs: (a == c) + (b == d). Fits all five sample cases.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  for (int i = 0; i < T; i++) {
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    cout << (a == c) + (b == d) << "\n";
  }
  return 0;
}
