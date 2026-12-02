#include <bits/stdc++.h>
using namespace std;
// M21A6 HKOI Online Judge: greet by time of day (HHMM + name).
// Boundaries deduced from the samples: morning 06:00-11:59,
// afternoon 12:00-17:59, evening 18:00-05:59.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int T;
  if (!(cin >> T)) return 0;
  string time, name;
  for (int i = 0; i < T; i++) {
    cin >> time;
    getline(cin, name);
    if (!name.empty() && name[0] == ' ') name = name.substr(1);
    int hh = stoi(time.substr(0, 2));
    string g = (hh >= 6 && hh < 12) ? "Good morning"
             : (hh >= 12 && hh < 18) ? "Good afternoon"
                                     : "Good evening";
    cout << g << ", " << name << "!\n";
  }
  return 0;
}
