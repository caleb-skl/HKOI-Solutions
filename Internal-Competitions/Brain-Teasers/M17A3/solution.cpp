#include <bits/stdc++.h>
using namespace std;
// M17A3 A+B or A-B?: deduced from the samples - if A > B output
// A + B, otherwise output A - B (the A == B case is not sampled;
// it falls in the subtract branch here).
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  long long A, B;
  if (!(cin >> A >> B)) return 0;
  cout << (A > B ? A + B : A - B) << "\n";
  return 0;
}
