#include <bits/stdc++.h>
using namespace std;
// M17A2 Different Languages: the multilingual one-line statement
// asks (Greek athroisma) for the SUM of the numbers.
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  if (!(cin >> N)) return 0;
  long long sum = 0, x;
  for (int i = 0; i < N; i++) { cin >> x; sum += x; }
  cout << sum << "\n";
  return 0;
}
