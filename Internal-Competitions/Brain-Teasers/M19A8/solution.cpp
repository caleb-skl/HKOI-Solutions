#include <bits/stdc++.h>
using namespace std;
// M19A8 An Easy Question: solve a linear equation in x given as a
// string (digits, '+', '-', '=', 'x'; "2x" means 2*x). Each side is
// parsed to a*x + b; the answer is guaranteed a positive integer.
pair<long long, long long> parseSide(const string& s) {
  long long a = 0, b = 0;
  int i = 0, n = (int)s.size();
  long long sign = 1;
  while (i < n) {
    if (s[i] == '+') { sign = 1; i++; continue; }
    if (s[i] == '-') { sign = -1; i++; continue; }
    long long num = 0; bool hasNum = false;
    while (i < n && isdigit(s[i])) { num = num * 10 + (s[i] - '0'); hasNum = true; i++; }
    if (i < n && s[i] == 'x') {
      a += sign * (hasNum ? num : 1);
      i++;
    } else {
      b += sign * num;
    }
    sign = 1;
  }
  return {a, b};
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  string s;
  if (!(cin >> s)) return 0;
  size_t eq = s.find('=');
  auto L = parseSide(s.substr(0, eq));
  auto R = parseSide(s.substr(eq + 1));
  long long x = (R.second - L.second) / (L.first - R.first);
  cout << x << "\n";
  return 0;
}
