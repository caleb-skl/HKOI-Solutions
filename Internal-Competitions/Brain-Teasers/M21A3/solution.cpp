#include <bits/stdc++.h>
using namespace std;
// M21A3 Guess the Leader: for each position, output the "leader" of
// the prefix - the most frequent digit so far, ties to the largest.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string s;
  for (int i = 0; i < T; i++) {
    cin >> s;
    int cnt[10] = {0};
    string out;
    for (char ch : s) {
      cnt[ch - '0']++;
      int lead = 0;
      for (int d = 0; d <= 9; d++)
        if (cnt[d] >= cnt[lead]) lead = d; // >= keeps the largest on ties
      out.push_back('0' + lead);
    }
    cout << out << "\n";
  }
  return 0;
}
