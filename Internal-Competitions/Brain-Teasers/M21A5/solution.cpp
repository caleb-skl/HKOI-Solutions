#include <bits/stdc++.h>
using namespace std;
// M21A5 lndIst1ngu1shable: the string mixes the digit '1' with the
// look-alikes 'I' (Roman 1) and 'l' (Roman L = 50). Maximal runs of
// {I, l} are read as Roman numerals (valid forms: I, II, III, L, LI,
// LII, LIII) and replaced by their value; each '1' stays "1".
// E.g. 1lI -> 1 | LI=51 -> "151"; lII -> "52"; 11l -> "1150".
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string s;
  for (int tc = 0; tc < T; tc++) {
    cin >> s;
    string out;
    for (size_t i = 0; i < s.size();) {
      if (s[i] == 'I' || s[i] == 'l') {
        size_t j = i;
        long long val = 0;
        while (j < s.size() && (s[j] == 'I' || s[j] == 'l')) {
          val += (s[j] == 'l' ? 50 : 1);
          j++;
        }
        out += to_string(val);
        i = j;
      } else {
        out.push_back(s[i]); // '1' (and anything else) passes through
        i++;
      }
    }
    cout << out << "\n";
  }
  return 0;
}
