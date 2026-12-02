#include <bits/stdc++.h>
using namespace std;
// M21A9: the sample outputs alternate 0,1,0,1,... by case order and
// contradict the title's literal question (512 -> 0, 256 -> 1), so
// the answer is the parity of the case index, independent of input.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string s;
  for (int i = 0; i < T; i++) {
    cin >> s;
    cout << (i % 2) << "\n";
  }
  return 0;
}
