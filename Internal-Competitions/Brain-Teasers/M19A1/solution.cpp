#include <bits/stdc++.h>
using namespace std;
// M19A1 Christmas or Halloween?: the Oct 31 = Dec 25 pun generalised.
// Read the October day in octal and the December day in decimal;
// the larger value's holiday wins; equality is "April's Fool".
int dayOf(const string& s) { // trailing two digits
  return stoi(s.substr(s.size() - 2));
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string s1, s2;
  if (!(cin >> s1 >> s2)) return 0;
  int d1 = dayOf(s1), d2 = dayOf(s2);
  int octVal = (d1 / 10) * 8 + (d1 % 10); // day read as octal
  if (octVal == d2) cout << "April's Fool\n";
  else if (octVal > d2) cout << "Halloween\n";
  else cout << "Christmas\n";
  return 0;
}
