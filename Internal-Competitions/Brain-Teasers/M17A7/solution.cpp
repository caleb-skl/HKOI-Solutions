#include <bits/stdc++.h>
using namespace std;
// M17A7 Morse Code: deduced from the four samples - the answer is
// 2*(number of dots) - (number of dashes) over all the strings.
// (Samples decode to 2TIMES/DOT/MINUS/DASH and give 10/-1/12/18.)
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  if (!(cin >> N)) return 0;
  long long dots = 0, dashes = 0;
  for (int i = 0; i < N; i++) {
    string s; cin >> s;
    for (char c : s) (c == '.' ? dots : dashes)++;
  }
  cout << 2 * dots - dashes << "\n";
  return 0;
}
