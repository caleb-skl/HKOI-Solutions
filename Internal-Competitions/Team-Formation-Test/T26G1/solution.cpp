#include <bits/stdc++.h>
using namespace std;

// T26G1 Digit Puzzle II.
// Given even integers A_1..A_N, insert +, - or * between consecutive
// numbers (standard precedence) to maximise the expression value;
// output that maximum. The expression is a sum of signed products of
// consecutive blocks. DP over the scan: state = signed product q of
// the currently open block, value = best completed sum S. Transitions
// for the next number a:
//   * : q -> q * a, S unchanged
//   + : close block (S + q), open new block q = +a
//   - : close block (S + q), open new block q = -a
// The + and - transitions collapse to two states using the best
// S + q over all states. Answer = max over states of S + q.
// State count is tiny: every block product satisfies
// |q| <= 1e9 + sum |A_i| (the guarantee applied to the expression
// where that block is formed and all other gaps are +), and every
// factor is 0 or >= 2 in absolute value, so a nonzero block has at
// most 30 factors; q ranges over suffix products of the scan, a
// chain of <= ~31 nonzero values plus 0.

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  if (!(cin >> N)) return 0;
  vector<long long> A(N);
  for (int i = 0; i < N; i++) cin >> A[i];
  unordered_map<long long, long long> dp, ndp;
  dp.reserve(128);
  ndp.reserve(128);
  dp[A[0]] = 0; // open block = first number, completed sum 0
  for (int i = 1; i < N; i++) {
    long long a = A[i];
    long long bestClose = LLONG_MIN;
    for (auto& kv : dp) bestClose = max(bestClose, kv.second + kv.first);
    ndp.clear();
    for (auto& kv : dp) {
      long long q = kv.first * a; // multiply
      auto it = ndp.find(q);
      if (it == ndp.end() || kv.second > it->second) ndp[q] = kv.second;
    }
    // close and open with +a or -a
    auto upd = [&](long long q, long long S) {
      auto it = ndp.find(q);
      if (it == ndp.end() || S > it->second) ndp[q] = S;
    };
    upd(a, bestClose);
    upd(-a, bestClose);
    dp.swap(ndp);
  }
  long long ans = LLONG_MIN;
  for (auto& kv : dp) ans = max(ans, kv.second + kv.first);
  cout << ans << "\n";
  return 0;
}
