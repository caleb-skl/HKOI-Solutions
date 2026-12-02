#include <bits/stdc++.h>
using namespace std;

// T26G2 Closing Ceremony.
// A string over {G,S,B} is vanishing iff it can be fully deleted by
// repeatedly removing two adjacent different letters. Verified by
// exhaustive BFS over all strings up to length 8: this holds iff the
// length is even and every letter count is <= length/2 (the three
// counts satisfy the triangle inequalities).
// For prefix k let A_k = 2*#(G) - k, B_k = 2*#(S) - k, C_k = 2*#(B) - k.
// Substring (l, r] is vanishing iff l = r (mod 2), A_r <= A_l,
// B_r <= B_l, C_r <= C_l. Counted per parity class by CDQ divide and
// conquer on the prefix index; the merge sweeps A descending and uses
// a static 2D Fenwick (over B, with sorted C vectors) plus two 1D
// Fenwicks for the inclusion-exclusion of the (B, C) dominance query.
// O(N log^3 N).

struct Pt {
  int A, B, C; // B, C compressed to [1..M]
};

static vector<Pt> a;
static long long ans = 0;

struct BIT1D {
  int n;
  vector<int> bit;
  BIT1D(int n = 0) { init(n); }
  void init(int n_) { n = n_; bit.assign(n + 1, 0); }
  void add(int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
  int sumPrefix(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
};

// Static 2D BIT over (B, C): point updates, rectangle prefix counts.
struct BIT2D {
  int n;
  vector<vector<int>> ys;
  vector<vector<int>> bit;
  BIT2D() {}
  BIT2D(const vector<Pt>& pts) { build(pts); }
  void build(const vector<Pt>& pts) {
    n = 0;
    for (auto& p : pts) n = max(n, p.B);
    ys.assign(n + 2, {});
    for (auto& p : pts)
      for (int x = p.B; x <= n; x += x & -x) ys[x].push_back(p.C);
    bit.assign(n + 2, {});
    for (int i = 1; i <= n; i++) {
      auto& v = ys[i];
      sort(v.begin(), v.end());
      v.erase(unique(v.begin(), v.end()), v.end());
      bit[i].assign(v.size() + 1, 0);
    }
  }
  void add(int B, int C, int val) {
    for (int x = B; x <= n; x += x & -x) {
      int j = lower_bound(ys[x].begin(), ys[x].end(), C) - ys[x].begin() + 1;
      for (; j < (int)bit[x].size(); j += j & -j) bit[x][j] += val;
    }
  }
  // count of added points with B' <= B and C' <= C
  int sumPrefix(int B, int C) const {
    long long s = 0;
    for (int x = B; x > 0; x -= x & -x) {
      int j = upper_bound(ys[x].begin(), ys[x].end(), C) - ys[x].begin();
      for (; j > 0; j -= j & -j) s += bit[x][j];
    }
    return (int)s;
  }
};

static BIT2D bit2;
static BIT1D bitB, bitC;
static long long addedCnt = 0;

static void add_point(const Pt& p, int val) {
  bit2.add(p.B, p.C, val);
  bitB.add(p.B, val);
  bitC.add(p.C, val);
  addedCnt += val;
}

// number of added points with B >= p.B and C >= p.C
static long long query_ge(const Pt& p) {
  long long total = addedCnt;
  long long bLess = bitB.sumPrefix(p.B - 1);
  long long cLess = bitC.sumPrefix(p.C - 1);
  long long bothLess = bit2.sumPrefix(p.B - 1, p.C - 1);
  return total - bLess - cLess + bothLess;
}

static vector<Pt> buf;
// CDQ on index; after the call, a[l..r] is sorted by A descending
// (merge-sort style, so merges sweep linearly with no allocations).
static void cdq(int l, int r) {
  if (l >= r) return;
  int mid = (l + r) / 2;
  cdq(l, mid);
  cdq(mid + 1, r);
  // Cross pairs: i in [l, mid], j in [mid+1, r]; need A_j <= A_i,
  // B_j <= B_i, C_j <= C_i. Both halves are sorted by A descending.
  int p = l;
  int addedEnd = l; // added points are a[l..addedEnd)
  for (int j = mid + 1; j <= r; j++) {
    while (p <= mid && a[p].A >= a[j].A) {
      add_point(a[p], +1);
      p++;
    }
    ans += query_ge(a[j]);
  }
  addedEnd = p;
  for (int i = l; i < addedEnd; i++) add_point(a[i], -1);
  // Merge the two halves by A descending.
  merge(a.begin() + l, a.begin() + mid + 1, a.begin() + mid + 1,
        a.begin() + r + 1, buf.begin(),
        [](const Pt& x, const Pt& y) { return x.A > y.A; });
  copy(buf.begin(), buf.begin() + (r - l + 1), a.begin() + l);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int N;
  if (!(cin >> N)) return 0;
  string s;
  cin >> s;
  vector<array<int, 3>> pref(N + 1, {0, 0, 0});
  for (int i = 0; i < N; i++) {
    pref[i + 1] = pref[i];
    if (s[i] == 'G') pref[i + 1][0]++;
    else if (s[i] == 'S') pref[i + 1][1]++;
    else pref[i + 1][2]++;
  }
  for (int parity = 0; parity < 2; parity++) {
    vector<array<int, 3>> raw;
    for (int k = parity; k <= N; k += 2) {
      int A = 2 * pref[k][0] - k;
      int B = 2 * pref[k][1] - k;
      int C = 2 * pref[k][2] - k;
      raw.push_back({A, B, C});
    }
    int M = raw.size();
    if (M < 2) continue;
    // compress B and C (A stays raw for sorting)
    vector<int> allB, allC;
    for (auto& t : raw) { allB.push_back(t[1]); allC.push_back(t[2]); }
    sort(allB.begin(), allB.end());
    allB.erase(unique(allB.begin(), allB.end()), allB.end());
    sort(allC.begin(), allC.end());
    allC.erase(unique(allC.begin(), allC.end()), allC.end());
    a.assign(M, {});
    for (int i = 0; i < M; i++) {
      a[i].A = raw[i][0];
      a[i].B = lower_bound(allB.begin(), allB.end(), raw[i][1]) - allB.begin() + 1;
      a[i].C = lower_bound(allC.begin(), allC.end(), raw[i][2]) - allC.begin() + 1;
    }
    bit2 = BIT2D(a);
    bitB.init(M + 2);
    bitC.init(M + 2);
    addedCnt = 0;
    buf.assign(M, {});
    cdq(0, M - 1);
  }
  cout << ans << "\n";
  return 0;
}
