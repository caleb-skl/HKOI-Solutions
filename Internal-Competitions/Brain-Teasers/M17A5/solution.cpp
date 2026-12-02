#include <bits/stdc++.h>
using namespace std;
// M17A5 Hidden Message: the statement sentence is an acrostic -
// its word initials spell "OUTPUT THE FIRST ODD NUMBER". If there
// is no odd number, output "Goodest English" (as printed).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  if (!(cin >> N)) return 0;
  for (int i = 0; i < N; i++) {
    long long x; cin >> x;
    if (x % 2 != 0) { cout << x << "\n"; return 0; }
  }
  cout << "Goodest English\n";
  return 0;
}
