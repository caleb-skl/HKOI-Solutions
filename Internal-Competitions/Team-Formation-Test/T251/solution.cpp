#include <vector>
#include <algorithm>
#include <cstdlib>

// T251 Moving Marvellous Marbles.
// Root the tree at 0. For edge (parent p, child c) let w[c] be the subtree
// surplus sum(A-B) over c's subtree; that many marbles must cross the edge
// upward, so the K=0 cost is sum_c |w[c]|.
//
// With one tunnel (u,v) carrying flow f (in the u->v direction), the flow on
// each tree edge of the u-v path drops by f (signed), so the saving over the
// K=0 cost is  sum_e (|g_e| - |g_e - f|) - |f|,  where g_e are the signed
// flows along the path in the u->v direction. For fixed f define
// psi_f(g) = |g| - |g-f|. With X_f(x) = sum of psi_f(w_e) over edges on the
// root->x path and Y_f(x) the same with psi_f(-w_e), the path sum for (u,v)
// equals X_f(u) + Y_f(v) - X_f(l) - Y_f(l), l = lca(u,v); a bottom-up pass
// maintaining subtree maxima of X_f and Y_f (with the two sides forced into
// different child subtrees of l) gives M(f) = max_{u,v} sum_e psi_f(g_e)
// in O(N). The best saving for this f is M(f) - f (take f >= 0; negative f
// is the same tunnel used the other way).
//
// Between consecutive distinct values of {|w_e|}, every psi_f(g_e) is
// linear in f, so M(f) - f is a maximum of linear functions, hence convex
// on each such interval, hence maximised at an endpoint. It therefore
// suffices to evaluate f in {|w_e|} (plus f = 0, saving 0). Candidates are
// tried in decreasing order and pruned by a cap bound: psi_f(g_e) is at
// most cap_e(f) = max(0, min(f, 2|w_e| - f)) in either direction, and a
// path has at most diam edges, so M(f) is at most the sum of the diam
// largest caps, computable in O(log N) from sorted |w_e| + prefix sums.
// Total O(N * #distinct |w_e|) worst case, much less after pruning.

long long redistribute(int N, int K, std::vector<int> A, std::vector<int> B,
                       std::vector<int> U, std::vector<int> V) {
  if (N <= 1) return 0;
  std::vector<std::vector<int>> adj(N);
  for (int i = 0; i < N - 1; i++) {
    adj[U[i]].push_back(V[i]);
    adj[V[i]].push_back(U[i]);
  }
  std::vector<int> parent(N, -1), order;
  order.reserve(N);
  order.push_back(0);
  parent[0] = -2;
  std::vector<int> deg(N, 0);
  for (size_t i = 0; i < order.size(); i++) {
    int x = order[i];
    for (int y : adj[x])
      if (parent[y] == -1) {
        parent[y] = x;
        deg[x]++;
        order.push_back(y);
      }
  }
  adj.clear();
  // Children in CSR form: kids[kidOff[x] .. kidOff[x+1]).
  std::vector<int> kidOff(N + 1, 0), kids(N - 1);
  for (int x = 0; x < N; x++) kidOff[x + 1] = kidOff[x] + deg[x];
  {
    std::vector<int> cur(kidOff.begin(), kidOff.end() - 1);
    for (int x = 1; x < N; x++) kids[cur[parent[x]]++] = x;
  }
  std::vector<long long> w(N, 0), aw(N, 0);
  __int128 base128 = 0;
  for (int i = N - 1; i >= 0; i--) {
    int x = order[i];
    long long s = (long long)A[x] - B[x];
    for (int k = kidOff[x]; k < kidOff[x + 1]; k++) s += w[kids[k]];
    w[x] = s;
    aw[x] = s >= 0 ? s : -s;
    if (x != 0) base128 += aw[x];
  }
  long long base = (long long)base128;
  if (K == 0) return base;

  // Tree diameter in edges (used by the cap bound).
  std::vector<int> height(N, 0);
  int diam = 0;
  for (int i = N - 1; i >= 0; i--) {
    int x = order[i], h1 = 0, h2 = 0;
    for (int k = kidOff[x]; k < kidOff[x + 1]; k++) {
      int h = height[kids[k]] + 1;
      if (h > h1) { h2 = h1; h1 = h; } else if (h > h2) { h2 = h; }
    }
    height[x] = h1;
    diam = std::max(diam, h1 + h2);
  }

  // Sorted |w| over edges + prefix sums, for candidates and the cap bound.
  std::vector<long long> aws;
  aws.reserve(N - 1);
  for (int x = 1; x < N; x++)
    if (w[x] != 0) aws.push_back(aw[x]);
  std::sort(aws.begin(), aws.end());
  const int E = (int)aws.size();
  std::vector<long long> pref(E + 1, 0);
  for (int i = 0; i < E; i++) pref[i + 1] = pref[i] + aws[i];
  std::vector<long long> cand = aws;
  cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
  std::sort(cand.begin(), cand.end(), std::greater<long long>());

  // Cap bound on M(f): sum of the diam largest cap_e(f), minus f.
  auto capBound = [&](long long f) -> __int128 {
    int mid = std::lower_bound(aws.begin(), aws.end(), f) - aws.begin();
    long long cntBig = E - mid;  // |w| >= f: cap = f each
    __int128 sum = 0;
    long long take = diam;
    if (cntBig >= take) return (__int128)diam * f - f;
    sum += (__int128)cntBig * f;
    take -= cntBig;
    int lo = std::lower_bound(aws.begin(), aws.begin() + mid, (f + 1) / 2) - aws.begin();
    long long k = std::min<long long>(take, mid - lo);  // largest |w| in [f/2, f)
    if (k > 0) sum += (__int128)2 * (pref[mid] - pref[mid - (int)k]) - (__int128)k * f;
    return sum - f;
  };

  // Try candidates in decreasing cap-bound order so a good saving is
  // found early and prunes the rest.
  std::vector<std::pair<__int128, long long>> candB;
  candB.reserve(cand.size());
  for (long long f : cand) candB.push_back({capBound(f), f});
  std::sort(candB.begin(), candB.end(),
            [](const auto& a, const auto& b) { return a.first > b.first; });

  std::vector<long long> X(N), Y(N), subX(N), subY(N);
  long long best = 0;
  for (auto& cf : candB) {
    long long f = cf.second;
    if (cf.first <= best) continue;
    X[0] = Y[0] = 0;
    for (int i = 1; i < N; i++) {
      int x = order[i], p = parent[x];
      X[x] = X[p] + (aw[x] - std::llabs(w[x] - f));
      Y[x] = Y[p] + (aw[x] - std::llabs(w[x] + f));
    }
    long long M = 0;
    for (int i = N - 1; i >= 0; i--) {
      int x = order[i];
      int kb = kidOff[x], ke = kidOff[x + 1];
      if (kb == ke) { subX[x] = X[x]; subY[x] = Y[x]; continue; }
      if (ke - kb == 1) {
        int c = kids[kb];
        subX[x] = std::max(X[x], subX[c]);
        subY[x] = std::max(Y[x], subY[c]);
        long long cand1 = subY[c] - Y[x];  // u = x, v in c's subtree
        long long cand2 = subX[c] - X[x];  // u in c's subtree, v = x
        long long m = std::max(cand1, cand2);
        if (m > M) M = m;
        continue;
      }
      long long sx = X[x], sy = Y[x];
      long long bx1 = X[x], bx2 = 0, by1 = Y[x], by2 = 0;
      int bx1id = -1, by1id = -1;
      bool hasBx2 = false, hasBy2 = false;
      for (int k = kb; k < ke; k++) {
        int c = kids[k];
        if (subX[c] > sx) sx = subX[c];
        if (subY[c] > sy) sy = subY[c];
        if (subX[c] > bx1) { bx2 = bx1; hasBx2 = true; bx1 = subX[c]; bx1id = c; }
        else if (!hasBx2 || subX[c] > bx2) { bx2 = subX[c]; hasBx2 = true; }
        if (subY[c] > by1) { by2 = by1; hasBy2 = true; by1 = subY[c]; by1id = c; }
        else if (!hasBy2 || subY[c] > by2) { by2 = subY[c]; hasBy2 = true; }
      }
      subX[x] = sx;
      subY[x] = sy;
      long long ps = 0;
      bool has = false;
      if (bx1id != by1id) { ps = (bx1 - X[x]) + (by1 - Y[x]); has = true; }
      if (hasBy2) {
        long long v = (bx1 - X[x]) + (by2 - Y[x]);
        if (!has || v > ps) { ps = v; has = true; }
      }
      if (hasBx2) {
        long long v = (bx2 - X[x]) + (by1 - Y[x]);
        if (!has || v > ps) { ps = v; has = true; }
      }
      if (has && ps > M) M = ps;
    }
    if (M - f > best) best = M - f;
  }
  return base - best;
}
