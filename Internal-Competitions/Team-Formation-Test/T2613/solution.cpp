#include <string>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// T2613 Triple Keys.
// Answer for a start cell s = 2 * (minimum, over one S cell a, one C cell b
// and one T cell c, of the semiperimeter of the bounding box of {s,a,b,c}).
// (For 4 points in the L1 metric the shortest closed tour through them is
// exactly twice the semiperimeter of their bounding box: the tour's row
// projection is a closed walk visiting all four rows, so it costs at least
// twice the row range, likewise for columns, and a tour attaining both
// bounds always exists for 4 points.)
//
// Per query, each type's cells are restricted to its Pareto frontier around
// s (per quadrant, cells not dominated in both |dr| and |dc|): replacing a
// chosen cell by a dominating frontier cell of the same type and quadrant
// never grows the box, so the restriction is exact. Frontiers are tiny in
// practice; the triple loop is pruned by the incumbent best.

static int N;
static vector<string> G;
static vector<int> rowCols[3][1705]; // per type, per row: sorted columns
static vector<int> distT[3];         // distance transform per type
static vector<int> memo;             // per cell answer, -1 = unknown

static int typeIdx(char ch) {
  if (ch == 'S') return 0;
  if (ch == 'C') return 1;
  if (ch == 'T') return 2;
  return -1;
}

static vector<int> makeDist(const vector<pair<int, int>>& cells) {
  const int INF = 1e9;
  vector<int> d(N * N, INF);
  for (auto& p : cells) d[p.first * N + p.second] = 0;
  for (int r = 0; r < N; r++)
    for (int c = 0; c < N; c++) {
      int v = d[r * N + c];
      if (r) v = min(v, d[(r - 1) * N + c] + 1);
      if (c) v = min(v, d[r * N + c - 1] + 1);
      d[r * N + c] = v;
    }
  for (int r = N - 1; r >= 0; r--)
    for (int c = N - 1; c >= 0; c--) {
      int v = d[r * N + c];
      if (r + 1 < N) v = min(v, d[(r + 1) * N + c] + 1);
      if (c + 1 < N) v = min(v, d[r * N + c + 1] + 1);
      d[r * N + c] = v;
    }
  return d;
}

void triple_keys(int n, vector<string> A) {
  N = n;
  G = A;
  vector<pair<int, int>> cells[3];
  for (int r = 0; r < N; r++)
    for (int c = 0; c < N; c++) {
      int t = typeIdx(G[r][c]);
      if (t >= 0) {
        rowCols[t][r].push_back(c);
        cells[t].push_back({r, c});
      }
    }
  for (int t = 0; t < 3; t++) distT[t] = makeDist(cells[t]);
  memo.assign(N * N, -1);
}

struct Cand {
  int dr, dc, l1;
};

// Pareto frontier of type t around (x, y), restricted to the diamond of
// radius UB (any cell of an optimal triple has L1 distance <= answer <= UB).
// Rows are scanned in increasing |dr| per quadrant; a cell joins the
// frontier only if its |dc| beats every closer row's |dc| in that quadrant
// (otherwise a closer-row cell dominates it), so each row costs one binary
// search per side instead of a scan of all its cells.
static vector<Cand> frontier(int t, int x, int y, int UB) {
  vector<Cand> keep;
  // side = 0: columns >= y; side = 1: columns <= y
  for (int rsign = 0; rsign < 2; rsign++) {
    int mindc[2] = {INT_MAX, INT_MAX};
    for (int adr = 0; adr <= UB; adr++) {
      int r = rsign ? x - adr : x + adr;
      if (r < 0 || r >= N) break;
      if (adr > 0 && mindc[0] == 0 && mindc[1] == 0) break;
      const vector<int>& cols = rowCols[t][r];
      if (cols.empty()) continue;
      int rem = UB - adr;
      for (int side = 0; side < 2; side++) {
        auto it = side == 0 ? lower_bound(cols.begin(), cols.end(), y)
                            : upper_bound(cols.begin(), cols.end(), y);
        int c;
        if (side == 0) {
          if (it == cols.end()) continue;
          c = *it;
        } else {
          if (it == cols.begin()) continue;
          --it;
          c = *it;
        }
        int dc = c - y;
        if (abs(dc) > rem) continue;
        if (abs(dc) < mindc[side]) {
          mindc[side] = abs(dc);
          keep.push_back({r - x, dc, adr + abs(dc)});
        }
      }
    }
  }
  sort(keep.begin(), keep.end(),
       [](const Cand& a, const Cand& b) { return a.l1 < b.l1; });
  keep.erase(unique(keep.begin(), keep.end(),
                    [](const Cand& a, const Cand& b) {
                      return a.dr == b.dr && a.dc == b.dc;
                    }),
             keep.end());
  return keep;
}

int minimum_time(int R, int C) {
  int& mem = memo[R * N + C];
  if (mem >= 0) return mem;
  int UB = distT[0][R * N + C] + distT[1][R * N + C] + distT[2][R * N + C];
  vector<Cand> F[3];
  for (int t = 0; t < 3; t++) F[t] = frontier(t, R, C, UB);
  int best = UB;
  for (auto& a : F[0]) {
    if (a.l1 >= best) break;
    int mnR = min(0, a.dr), mxR = max(0, a.dr);
    int mnC = min(0, a.dc), mxC = max(0, a.dc);
    for (auto& b : F[1]) {
      int mnR2 = min(mnR, b.dr), mxR2 = max(mxR, b.dr);
      int mnC2 = min(mnC, b.dc), mxC2 = max(mxC, b.dc);
      int semi2 = (mxR2 - mnR2) + (mxC2 - mnC2);
      if (semi2 >= best) continue;
      for (auto& c : F[2]) {
        int v = (max(mxR2, c.dr) - min(mnR2, c.dr)) +
                (max(mxC2, c.dc) - min(mnC2, c.dc));
        if (v < best) best = v;
      }
    }
  }
  mem = 2 * best;
  return mem;
}
