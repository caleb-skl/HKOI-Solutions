#include <bits/stdc++.h>
using namespace std;

// T26G3 Annoying Advertisements II.
// N rounds alternate colouring (odd) and reward (even). You start with
// 1 uncoloured runner. Colouring round: you must pass one gate; gate 0
// (if offered) keeps your colour, gate a >= 1 sets your colour to a.
// Reward round: you must pass one gate; if your colour equals the
// gate's colour B_j you gain X_j extra runners (additive), else 0.
// Maximise the final number of runners = 1 + total gain.
// DP over colours: dp[c] = best total gain ending with colour c.
// Only the global maximum G and per-colour values of reachable
// colours are kept (hash map). Values never decrease, so G is
// maintained incrementally:
//  - reward round: dp[c] += X for offered c that are reachable.
//  - colouring round with a 0 gate: offered colours rise to G.
//  - colouring round without a 0 gate: the reachable set resets to
//    exactly the offered colours, all at value G.
// Total work O(sum C_i).

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  long long K;
  if (!(cin >> N >> K)) return 0;
  unordered_map<int, long long> val;
  val.reserve(1 << 15);
  val[0] = 0; // uncoloured
  long long G = 0;
  for (int i = 1; i <= N; i++) {
    int C;
    cin >> C;
    if (i % 2 == 1) {
      // colouring round
      vector<int> A(C);
      bool hasZero = false;
      for (int j = 0; j < C; j++) {
        cin >> A[j];
        if (A[j] == 0) hasZero = true;
      }
      if (!hasZero) {
        val.clear();
        for (int a : A) val[a] = G;
      } else {
        for (int a : A)
          if (a != 0) val[a] = G;
      }
    } else {
      // reward round
      for (int j = 0; j < C; j++) {
        int b;
        long long x;
        cin >> b >> x;
        auto it = val.find(b);
        if (it != val.end()) {
          it->second += x;
          if (it->second > G) G = it->second;
        }
      }
    }
  }
  cout << (1 + G) << "\n";
  return 0;
}
