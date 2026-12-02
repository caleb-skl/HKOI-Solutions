#include <bits/stdc++.h>
using namespace std;
// M17A6 Morse's Circle: the title is a typo for MOSER's circle -
// the maximum number of regions of a circle cut by all chords
// between N points on the circumference: C(N,4) + C(N,2) + 1.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  long long N;
  if (!(cin >> N)) return 0;
  auto C2 = [](long long n) { return n < 2 ? 0 : n * (n - 1) / 2; };
  auto C4 = [](long long n) { return n < 4 ? 0 : n * (n - 1) * (n - 2) * (n - 3) / 24; };
  cout << C4(N) + C2(N) + 1 << "\n";
  return 0;
}
