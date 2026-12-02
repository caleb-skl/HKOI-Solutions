// T242 Perfect Tour — see README.md for the full derivation.
//
// Model: pillars are the cells (odd, odd); use pillar-lattice coordinates
// (r, c) for the cell (2r+1, 2c+1). Every coin is the midpoint of a jump:
//   - exactly one coordinate even -> a unique horizontal/vertical edge;
//   - both coordinates even -> one of the two diagonals of its block.
// A Perfect Tour is an Eulerian circuit of the resulting pillar graph using
// every coin-edge exactly once: all degrees even + one component.
//
// Parity: fix all diagonal coins to the "main" diagonal (top-left to
// bottom-right). Flipping a block toggles the parity of all four corners, so
// with rhs[p] = (fixed-edge parity at p) XOR (main-diagonal parity at p) we
// need flip values f_b with sum_{b ni p} f_b = rhs[p] for every pillar p.
// That incidence system (blocks vs. pillars of a grid) has the unique
// candidate f*(block (r,c)) = XOR of rhs over the rectangle [0..r]x[0..c],
// valid iff every row and column of rhs has even parity; it is feasible iff
// f* = 0 on every block without a diagonal coin. The "area" of {f* = 1} is
// computed by a row sweep whose column-parity profile is maintained as a
// transition set in a treap augmented with an alternating sum; f* on coin
// blocks is evaluated with an offline Fenwick sweep. Then Hierholzer.
#include <algorithm>
#include <numeric>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

void report(std::vector<int> U, std::vector<int> V);

namespace {

inline long long key2(int r, int c) {
  return (static_cast<long long>(r) << 32) | static_cast<unsigned int>(c);
}

// ---- treap of transition columns, augmented with size + alternating sum --
// For sorted transitions t_1 < ... < t_m and width limit L, the total width
// where the suffix-toggle parity is 1 equals sum_i (-1)^{i+1} (L - t_i).
struct Treap {
  int key;
  unsigned pri;
  int sz;
  long long alt;  // alternating sum of this subtree's sequence
  Treap *l, *r;
  explicit Treap(int k, unsigned p, long long L)
      : key(k), pri(p), sz(1), alt(L - k), l(nullptr), r(nullptr) {}
};

int tsz(Treap* t) { return t ? t->sz : 0; }
long long talt(Treap* t) { return t ? t->alt : 0; }

void tupd(Treap* t, long long L) {
  if (!t) return;
  t->sz = 1 + tsz(t->l) + tsz(t->r);
  long long a = talt(t->l);
  int cntL = tsz(t->l);
  long long mid = (cntL % 2 == 0) ? (L - t->key) : -(L - t->key);
  long long ar = talt(t->r);
  long long rpart = (cntL % 2 == 0) ? -ar : ar;
  t->alt = a + mid + rpart;
}

// split by key: left < key, right >= key
void tsplit(Treap* t, int key, Treap*& a, Treap*& b, long long L) {
  if (!t) { a = b = nullptr; return; }
  if (t->key < key) {
    tsplit(t->r, key, t->r, b, L);
    a = t; tupd(a, L);
  } else {
    tsplit(t->l, key, a, t->l, L);
    b = t; tupd(b, L);
  }
}

Treap* tmerge(Treap* a, Treap* b, long long L) {
  if (!a) return b;
  if (!b) return a;
  if (a->pri < b->pri) {
    a->r = tmerge(a->r, b, L);
    tupd(a, L);
    return a;
  }
  b->l = tmerge(a, b->l, L);
  tupd(b, L);
  return b;
}

// toggle membership of column `key` in the transition set
void ttoggle(Treap*& root, int key, unsigned pri, long long L) {
  Treap *a, *midR;
  tsplit(root, key, a, midR, L);
  Treap *mid, *b;
  tsplit(midR, key + 1, mid, b, L);
  if (!mid) mid = new Treap(key, pri, L);
  else mid = nullptr;  // was present -> remove (subtree leaked, fine)
  root = tmerge(a, tmerge(mid, b, L), L);
}

struct DSU {
  std::vector<int> p, s;
  explicit DSU(int n = 0) { init(n); }
  void init(int n) { p.resize(n); s.assign(n, 1); std::iota(p.begin(), p.end(), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (s[a] < s[b]) std::swap(a, b);
    p[b] = a; s[a] += s[b];
  }
};

// Fenwick tree over GF(2) (xor), 0-indexed external interface.
struct Fenwick {
  int n;
  std::vector<int> bit;
  explicit Fenwick(int n = 0) { init(n); }
  void init(int n_) { n = n_; bit.assign(n + 1, 0); }
  void toggle(int idx) { for (int i = idx + 1; i <= n; i += i & -i) bit[i] ^= 1; }
  int prefix(int idx) const {  // xor over [0..idx]; idx may be -1 -> 0
    int res = 0;
    for (int i = idx + 1; i > 0; i -= i & -i) res ^= bit[i];
    return res;
  }
};

}  // namespace

bool perfect_tour(int N, int M, int K,
                  std::vector<int> X, std::vector<int> Y) {
  const int P = (N + 1) / 2;  // pillar rows
  const int Q = (M + 1) / 2;  // pillar cols
  if (K == 0) return false;

  std::vector<std::pair<long long, long long>> edges;  // endpoint keys key2(r,c)
  edges.reserve(K);
  struct Block { int r, c; };
  std::vector<Block> blocks;  // blocks holding a diagonal coin
  std::unordered_map<long long, char> rhsMap;
  auto toggleRhs = [&](int r, int c) {
    long long k = key2(r, c);
    auto it = rhsMap.find(k);
    if (it == rhsMap.end()) rhsMap.emplace(k, 1);
    else if (it->second == 1) rhsMap.erase(it);
    else it->second = 1;
  };

  for (int i = 0; i < K; ++i) {
    int x = X[i], y = Y[i];
    bool xe = (x % 2 == 0), ye = (y % 2 == 0);
    if (!xe && ye) {  // horizontal edge, pillar row (x-1)/2
      int r = (x - 1) / 2, c1 = (y - 2) / 2, c2 = y / 2;
      edges.emplace_back(key2(r, c1), key2(r, c2));
      toggleRhs(r, c1); toggleRhs(r, c2);
    } else if (xe && !ye) {  // vertical edge, pillar col (y-1)/2
      int c = (y - 1) / 2, r1 = (x - 2) / 2, r2 = x / 2;
      edges.emplace_back(key2(r1, c), key2(r2, c));
      toggleRhs(r1, c); toggleRhs(r2, c);
    } else {  // both even: diagonal coin in block ((x-2)/2, (y-2)/2)
      int br = (x - 2) / 2, bc = (y - 2) / 2;
      blocks.push_back({br, bc});
      toggleRhs(br, bc);          // main-diagonal corner A
      toggleRhs(br + 1, bc + 1);  // main-diagonal corner D
    }
  }

  // Support points of rhs.
  std::vector<std::pair<int, int>> pts;
  pts.reserve(rhsMap.size());
  for (auto& kv : rhsMap) {
    int r = static_cast<int>(kv.first >> 32);
    int c = static_cast<int>(kv.first & 0xffffffffLL);
    pts.emplace_back(r, c);
  }

  // Consistency: every pillar row / column of rhs has even parity.
  {
    std::unordered_map<int, char> rp, cp;
    for (auto& pt : pts) {
      rp[pt.first] ^= 1;
      cp[pt.second] ^= 1;
    }
    for (auto& kv : rp) if (kv.second) return false;
    for (auto& kv : cp) if (kv.second) return false;
  }

  // Sort support points by row once; reused by both sweeps below.
  std::sort(pts.begin(), pts.end());

  // --- Area of {f* = 1} over all blocks (rows 0..P-2, cols 0..Q-2). ---
  long long area = 0;
  {
    const long long L = Q - 1;  // block columns are [0, Q-2], half-open [0, L)
    std::mt19937 rng(0x24242424u);
    Treap* root = nullptr;
    size_t i = 0;
    // distinct active rows <= P-2 with at least one point with col <= Q-2
    std::vector<std::pair<int, std::vector<int>>> rows;
    while (i < pts.size()) {
      int r = pts[i].first;
      std::vector<int> cols;
      while (i < pts.size() && pts[i].first == r) {
        if (pts[i].second <= Q - 2) cols.push_back(pts[i].second);
        ++i;
      }
      if (r <= P - 2 && !cols.empty()) rows.emplace_back(r, std::move(cols));
    }
    for (size_t j = 0; j < rows.size(); ++j) {
      int r = rows[j].first;
      for (int c : rows[j].second) ttoggle(root, c, rng(), L);
      long long height = (j + 1 < rows.size() ? rows[j + 1].first : P - 1) - r;
      area += height * talt(root);
    }
  }

  // --- f* on each diagonal-coin block (offline Fenwick sweep). ---
  std::vector<int> blockFlip(blocks.size(), 0);
  long long onesOnBlocks = 0;
  {
    // compress support columns
    std::vector<int> allCols;
    allCols.reserve(pts.size());
    for (auto& pt : pts) allCols.push_back(pt.second);
    std::sort(allCols.begin(), allCols.end());
    allCols.erase(std::unique(allCols.begin(), allCols.end()), allCols.end());
    std::vector<int> order(blocks.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int a, int b) { return blocks[a].r < blocks[b].r; });
    Fenwick fw(static_cast<int>(allCols.size()));
    size_t i = 0;
    for (int bi : order) {
      int br = blocks[bi].r, bc = blocks[bi].c;
      while (i < pts.size() && pts[i].first <= br) {
        int ci = static_cast<int>(std::lower_bound(allCols.begin(), allCols.end(),
                                                   pts[i].second) - allCols.begin());
        fw.toggle(ci);
        ++i;
      }
      int ci = static_cast<int>(std::upper_bound(allCols.begin(), allCols.end(), bc) -
                                 allCols.begin()) - 1;
      int f = fw.prefix(ci);
      blockFlip[bi] = f;
      onesOnBlocks += f;
    }
  }

  if (area != onesOnBlocks) return false;  // f* = 1 on some coin-free block

  // --- Choose diagonals and add them as edges. ---
  for (size_t i = 0; i < blocks.size(); ++i) {
    int br = blocks[i].r, bc = blocks[i].c;
    if (blockFlip[i] == 0) edges.emplace_back(key2(br, bc), key2(br + 1, bc + 1));
    else edges.emplace_back(key2(br, bc + 1), key2(br + 1, bc));
  }

  // --- Compress pillars, check connectivity, Hierholzer. ---
  std::vector<long long> verts;
  verts.reserve(edges.size() * 2);
  for (auto& e : edges) { verts.push_back(e.first); verts.push_back(e.second); }
  std::sort(verts.begin(), verts.end());
  verts.erase(std::unique(verts.begin(), verts.end()), verts.end());
  const int V = static_cast<int>(verts.size());
  auto vid = [&](long long k) {
    return static_cast<int>(std::lower_bound(verts.begin(), verts.end(), k) - verts.begin());
  };
  const int E = static_cast<int>(edges.size());
  std::vector<int> U(E), W(E);
  DSU dsu(V);
  for (int i = 0; i < E; ++i) {
    U[i] = vid(edges[i].first);
    W[i] = vid(edges[i].second);
    dsu.unite(U[i], W[i]);
  }
  int root0 = dsu.find(U[0]);
  for (int i = 0; i < E; ++i) if (dsu.find(U[i]) != root0) return false;

  std::vector<std::vector<std::pair<int, int>>> adj(V);  // (to, edge id)
  for (int i = 0; i < E; ++i) {
    adj[U[i]].emplace_back(W[i], i);
    adj[W[i]].emplace_back(U[i], i);
  }
  std::vector<char> used(E, 0);
  std::vector<size_t> it(V, 0);
  std::vector<int> stack, circuit;
  stack.push_back(U[0]);
  while (!stack.empty()) {
    int v = stack.back();
    while (it[v] < adj[v].size() && used[adj[v][it[v]].second]) ++it[v];
    if (it[v] == adj[v].size()) {
      circuit.push_back(v);
      stack.pop_back();
    } else {
      auto [to, eid] = adj[v][it[v]++];
      used[eid] = 1;
      stack.push_back(to);
    }
  }
  if (static_cast<int>(circuit.size()) != E + 1) return false;
  std::reverse(circuit.begin(), circuit.end());

  std::vector<int> outU, outV;
  outU.reserve(E + 1);
  outV.reserve(E + 1);
  for (int v : circuit) {
    long long k = verts[v];
    int r = static_cast<int>(k >> 32);
    int c = static_cast<int>(k & 0xffffffffLL);
    outU.push_back(2 * r + 1);
    outV.push_back(2 * c + 1);
  }
  report(outU, outV);
  return true;
}
