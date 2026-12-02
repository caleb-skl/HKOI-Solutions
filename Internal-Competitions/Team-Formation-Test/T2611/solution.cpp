#include <bits/stdc++.h>
using namespace std;

// T2611 Gem Collection.
// N types x N gems; measure(S), |S| = N, returns the number of same-type
// pairs inside S. Outline:
//  * Bootstrap: scan the full set with a core C of N-1 gems. The
//    minimum-value class is the union of whole types missing from C
//    (some type is always missing). Pair-tests inside that class,
//    padded with core gems (their types are absent from the class, so
//    each value is a constant plus the match indicator), extract the
//    first pure group P. The bootstrap scan's classes are reused as
//    the first partition of the remaining pool.
//  * With P known, pair-tests padded with N-2 gems of P are exact:
//    measure({a, b} + pad) = C(N-2,2) + [type(a) = type(b)], and
//    pairs(C) of any core C is one query (pad C with a P gem, which
//    matches no core gem).
//  * Splitting: a scan of a pool S with an internal core partitions
//    S\core into classes by match count (each class is a union of
//    whole types, minus core gems). Core gems are attached to their
//    class by exact pair-tests against a few class gems; a core gem
//    that finds no mate becomes a stray. Small pools (<= 5 types)
//    are finished by direct pair-test extraction.
//  * Assembly: every stray is placed by binary search over the
//    partial clusters: a query whose core holds the representatives
//    of half the candidate clusters (filled up with P gems, which
//    match nothing) answers whether the stray's type is in that
//    half, so ~log2(#clusters) queries place each stray. Remaining
//    partial clusters of one type are then merged by rep tests.
// Query count on random tests: ~3-8 x 10^4 for N = 100 (cap 128000).

int measure(vector<int> I);
void report(vector<int> I);

static int Gn;
static vector<int> purePad;  // N-2 gems of one known pure group
static vector<int> pureFull; // all N gems of that group (for filling)
static mt19937 rng(20261130);

static int do_measure(const vector<int>& v) { return measure(v); }

static bool same_type(int a, int b) {
  vector<int> q = purePad;
  q.push_back(a);
  q.push_back(b);
  int base = (Gn - 2) * (Gn - 3) / 2;
  return do_measure(q) == base + 1;
}

// Split S into single-type clusters by pair-tests (any S; clusters may
// be partial if S does not contain every mate).
static vector<vector<int>> extract_clusters(vector<int> S) {
  vector<vector<int>> out;
  vector<int> pool = S;
  while (!pool.empty()) {
    int r = pool[0];
    vector<int> grp = {r};
    vector<int> next;
    for (size_t i = 1; i < pool.size(); i++) {
      int x = pool[i];
      if ((int)grp.size() == Gn) { next.push_back(x); continue; }
      if (same_type(r, x)) grp.push_back(x);
      else next.push_back(x);
    }
    out.push_back(grp);
    pool.swap(next);
  }
  return out;
}

struct SplitResult {
  vector<vector<int>> clusters; // single-type sets (maybe partial)
  vector<int> strays;           // single gems pending assembly
};

// Attach each loose gem to a class by probing up to 8 gems per class
// (small classes first), then recurse into every class.
static SplitResult process_classes(vector<vector<int>> classes,
                                   vector<int> loose) {
  SplitResult res;
  sort(classes.begin(), classes.end(),
       [](const vector<int>& a, const vector<int>& b) { return a.size() < b.size(); });
  for (int c : loose) {
    bool placed = false;
    for (auto& J : classes) {
      int lim = min((int)J.size(), 8);
      for (int i = 0; i < lim; i++) {
        if (same_type(c, J[i])) {
          J.push_back(c);
          placed = true;
          break;
        }
      }
      if (placed) break;
    }
    if (!placed) res.strays.push_back(c);
  }
  for (auto& J : classes) {
    if (J.empty()) continue;
    if ((int)J.size() == Gn) {
      res.clusters.push_back(J);
      continue;
    }
    if ((int)J.size() <= 5 * Gn) {
      auto cs = extract_clusters(J);
      res.clusters.insert(res.clusters.end(), cs.begin(), cs.end());
      continue;
    }
    // Scan J with an internal core. The core is a uniformly random
    // (N-1)-subset of J (shuffle, then take the front): with a
    // positional core, adversarial gem layouts (types sorted or
    // perfectly interleaved) make every count equal and the scan
    // splits nothing; a random core gives Poisson-spread counts for
    // every layout.
    shuffle(J.begin(), J.end(), rng);
    vector<int> core(J.begin(), J.begin() + (Gn - 1));
    vector<char> inCore(Gn * Gn, 0);
    for (int g : core) inCore[g] = 1;
    vector<int> pc_q = core;
    pc_q.push_back(purePad[0]);
    int pc = do_measure(pc_q); // pairs(core)
    unordered_map<int, vector<int>> byMatch;
    for (int x : J) {
      if (inCore[x]) continue;
      vector<int> q = core;
      q.push_back(x);
      int m = do_measure(q) - pc;
      byMatch[m].push_back(x);
    }
    vector<vector<int>> sub;
    for (auto& kv : byMatch) sub.push_back(kv.second);
    SplitResult sub_res = process_classes(sub, core);
    res.clusters.insert(res.clusters.end(), sub_res.clusters.begin(), sub_res.clusters.end());
    res.strays.insert(res.strays.end(), sub_res.strays.begin(), sub_res.strays.end());
  }
  return res;
}

// Binary-search placement: return the index of the piece whose type
// matches gem g. Pieces are pairwise different types; every gem's
// type is present. Core = reps of the candidate half + pureFull fill.
static int find_piece(int g, const vector<vector<int>>& pieces) {
  int lo = 0, hi = (int)pieces.size() - 1;
  while (lo < hi) {
    int mid = (lo + hi) / 2;
    // candidates [lo..mid]
    vector<int> core;
    for (int i = lo; i <= mid; i++) core.push_back(pieces[i][0]);
    int fill = (Gn - 1) - (int)core.size();
    for (int i = 0; i < fill; i++) core.push_back(pureFull[i]);
    vector<int> q = core;
    q.push_back(g);
    int base = fill * (fill - 1) / 2;
    int v = do_measure(q);
    if (v == base + 1) hi = mid;
    else lo = mid + 1;
  }
  return lo;
}

void identify_gems(int N, int T) {
  Gn = N;
  int NN = N * N;
  vector<int> all(NN);
  iota(all.begin(), all.end(), 0);

  // Bootstrap core scan: minimum class = union of types missing from
  // the core (nonempty by pigeonhole).
  vector<int> core(all.begin(), all.begin() + (N - 1));
  unordered_map<int, vector<int>> byVal;
  int minVal = INT_MAX;
  for (size_t i = N - 1; i < all.size(); i++) {
    int x = all[i];
    vector<int> q = core;
    q.push_back(x);
    int v = do_measure(q);
    byVal[v].push_back(x);
    minVal = min(minVal, v);
  }
  vector<int> Z = byVal[minVal];
  vector<int> firstGroup;
  vector<char> used(NN, 0);
  if ((int)Z.size() == N) {
    firstGroup = Z;
  } else {
    vector<int> pad(core.begin(), core.begin() + (N - 2));
    int r = Z[0];
    int mx = INT_MIN;
    vector<pair<int, int>> tv;
    for (size_t i = 1; i < Z.size(); i++) {
      int x = Z[i];
      vector<int> q = pad;
      q.push_back(r);
      q.push_back(x);
      int v = do_measure(q);
      tv.push_back({v, x});
      mx = max(mx, v);
    }
    firstGroup = {r};
    for (auto& pr : tv)
      if (pr.first == mx) firstGroup.push_back(pr.second);
  }
  vector<vector<int>> groups;
  groups.push_back(firstGroup);
  for (int g : firstGroup) used[g] = 1;
  purePad.assign(firstGroup.begin(), firstGroup.begin() + (N - 2));
  pureFull = firstGroup;

  // Reuse the bootstrap partition: classes are the byVal classes, with
  // the extracted group removed from Z; the bootstrap core gems are
  // the loose gems to attach.
  vector<vector<int>> classes;
  vector<char> inFirst(NN, 0);
  for (int g : firstGroup) inFirst[g] = 1;
  for (auto& kv : byVal) {
    vector<int> cls;
    for (int g : kv.second)
      if (!inFirst[g]) cls.push_back(g);
    if (!cls.empty()) classes.push_back(cls);
  }
  SplitResult res = process_classes(classes, core);
  vector<vector<int>> pieces;
  for (auto& c : res.clusters) {
    if ((int)c.size() == N) groups.push_back(c);
    else pieces.push_back(c);
  }
  // Place strays by binary search over pieces, verified by one pair
  // test. A stray whose type has no piece (all its mates were strays
  // too) starts an orphan piece.
  vector<vector<int>> orphanPieces;
  for (int s : res.strays) {
    bool done = false;
    if (!pieces.empty()) {
      int idx = find_piece(s, pieces);
      if (same_type(s, pieces[idx][0])) {
        pieces[idx].push_back(s);
        done = true;
      }
    }
    if (!done) {
      for (auto& p : orphanPieces) {
        if (same_type(s, p[0])) {
          p.push_back(s);
          done = true;
          break;
        }
      }
      if (!done) orphanPieces.push_back({s});
    }
  }
  for (auto& p : orphanPieces) pieces.push_back(p);
  // Merge partial pieces of the same type (few remain).
  bool progress = true;
  while (progress) {
    progress = false;
    for (size_t i = 0; i < pieces.size() && !progress; i++) {
      for (size_t j = i + 1; j < pieces.size(); j++) {
        if (same_type(pieces[i][0], pieces[j][0])) {
          pieces[i].insert(pieces[i].end(), pieces[j].begin(), pieces[j].end());
          pieces.erase(pieces.begin() + j);
          progress = true;
          break;
        }
      }
    }
  }
  for (auto& p : pieces) groups.push_back(p);
  for (auto& g : groups) report(g);
}
