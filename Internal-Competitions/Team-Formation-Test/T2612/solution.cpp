#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;

// T2612 Mini Metro II.
// Station types form alternating blocks on the circle. A block (l..r) of
// type tau costs sum_{i=l}^r W_{1-tau}[i] * (r+1-i): passengers wanting the
// other type ride to the first station of the next block (position r+1),
// passengers wanting tau are already at a tau station and pay 0.
// DP over block ends with a monotone convex hull trick.
// Station 0 is triangular (type 0), station N-1 is square (type 1); the
// last block's exit wraps to station 0, i.e. position N. O(N).

struct Hull {
  // lines y = m*x + b, m inserted non-increasing, x queried increasing.
  struct Line { int64 m, b; int64 value(int64 x) const { return m * x + b; } };
  deque<Line> dq;
  // true if l2 is unnecessary between l1 and l3 (all values int64, use __int128)
  static bool bad(const Line& l1, const Line& l2, const Line& l3) {
    // (b3 - b1) / (m1 - m3) <= (b2 - b1) / (m1 - m2)  -- careful with signs;
    // use cross multiplication with __int128:
    // intersection(l1,l2).x >= intersection(l2,l3).x  => l2 useless
    __int128 left = (__int128)(l3.b - l1.b) * (l1.m - l2.m);
    __int128 right = (__int128)(l2.b - l1.b) * (l1.m - l3.m);
    // denominators (m1-m2) and (m1-m3) are >= 0 for non-increasing slopes
    return left <= right;
  }
  void add_line(int64 m, int64 b) {
    Line nl{m, b};
    if (!dq.empty() && dq.back().m == m) {
      if (dq.back().b <= b) return;
      dq.pop_back();
    }
    while (dq.size() >= 2 && bad(dq[dq.size() - 2], dq[dq.size() - 1], nl)) dq.pop_back();
    dq.push_back(nl);
  }
  int64 query(int64 x) {
    while (dq.size() >= 2 && dq[0].value(x) >= dq[1].value(x)) dq.pop_front();
    return dq[0].value(x);
  }
  bool empty() const { return dq.empty(); }
};

int64 minimum_cost(int N, vector<int> T, vector<int> S) {
  // W0 = T (want triangular), W1 = S (want square)
  vector<int64> PW[2], PWi[2];
  for (int t = 0; t < 2; t++) {
    const vector<int>& W = (t == 0 ? T : S);
    PW[t].assign(N + 1, 0);
    PWi[t].assign(N + 1, 0);
    for (int i = 0; i < N; i++) {
      PW[t][i + 1] = PW[t][i] + W[i];
      PWi[t][i + 1] = PWi[t][i] + (int64)W[i] * i;
    }
  }
  // cost of block (l..r) of type tau: passengers wanting 1-tau
  auto block_cost = [&](int l, int r, int tau) -> int64 {
    int w = 1 - tau;
    int64 sumW = PW[w][r + 1] - PW[w][l];
    int64 sumWi = PWi[w][r + 1] - PWi[w][l];
    return (int64)(r + 1) * sumW - sumWi;
  };
  // dp[t] = min cost for prefix ending at current r with a block of type t
  vector<int64> dp_prev(2, INF64), dp_cur(2, INF64);
  // We iterate r from 0..N-1; hulls per type of the PREVIOUS block.
  // For block of type tau ending at r starting at l: prev block type 1-tau
  // ends at l-1. Base: l = 0 allowed only for tau = 0 (station 0 triangular).
  Hull hull[2];
  // Insert l = 0 candidate: prev "virtual" end at -1 with dp = 0 for tau=0's
  // predecessor state. We model base separately: for tau = 0, l = 0 gives
  // cost block_cost(0, r, 0) with no previous block.
  for (int r = 0; r < N; r++) {
    dp_cur = {INF64, INF64};
    for (int tau = 0; tau < 2; tau++) {
      int w = 1 - tau;
      int64 best = INF64;
      // base case: first block starts at 0 (only tau == 0)
      if (tau == 0) best = min(best, (int64)0 + block_cost(0, r, 0) - 0); // full block cost, prev = 0
      // transitions from hull of type 1-tau: lines indexed by l (block start),
      // line for l: m = -PW[w][l], b = dpPrevEnd[l-1] + PWi[w][l]
      // value at x = r+1: dp + block_cost(l, r, tau)
      if (!hull[1 - tau].empty()) {
        int64 cand = (int64)(r + 1) * PW[w][r + 1] - PWi[w][r + 1] + hull[1 - tau].query(r + 1);
        best = min(best, cand);
      }
      // Fix the base case: block_cost(0, r, 0) already includes full cost;
      // but the hull formula for tau=0 base would double count; base handled
      // directly above only for tau==0. For tau==0 the hull of type 1 also
      // applies (blocks alternating), fine.
      dp_cur[tau] = best;
    }
    // Now insert candidates for future blocks: a block of type tau ending
    // at r becomes the "previous end" for blocks of type 1-tau starting
    // at l = r+1. Line for future tau' = 1-tau uses w' = 1-tau' = tau:
    // m = -PW[tau][r+1], b = dp_cur[tau] + PWi[tau][r+1].
    for (int tau = 0; tau < 2; tau++) {
      if (dp_cur[tau] < INF64 / 2) {
        int wprime = tau; // for the next block of type 1-tau, w = 1-(1-tau) = tau
        hull[tau].add_line(-PW[wprime][r + 1], dp_cur[tau] + PWi[wprime][r + 1]);
      }
    }
    dp_prev = dp_cur;
  }
  return dp_prev[1]; // last block must be square (station N-1)
}
