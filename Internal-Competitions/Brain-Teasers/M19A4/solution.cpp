#include <bits/stdc++.h>
using namespace std;
// M19A4 The Last Digit: last digit of the triple factorial
// N!!! = N * (N-3) * (N-6) * ... (terms down to the smallest >= 1).
// Only the product mod 10 matters.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  long long N;
  if (!(cin >> N)) return 0;
  int ans = 1;
  for (long long k = N; k >= 1; k -= 3) ans = (ans * (int)(k % 10)) % 10;
  cout << ans << "\n";
  return 0;
}
