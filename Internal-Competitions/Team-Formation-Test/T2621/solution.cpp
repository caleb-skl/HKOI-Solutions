#include <bits/stdc++.h>
using namespace std;

// T2621 Chained Together.
// Greedy projection: student 0 goes to X; each later student moves to the
// point of ball(prev, K) closest to its current position (itself if already
// within K, else the node at distance dist-K from it towards prev). The scan
// stops at the first student who does not move: the current configuration is
// valid, so every later student is already within K of its (unchanged)
// predecessor and also stays. Answer = total distance travelled.

static const int LOG = 20; // 2^18 > 2e5

static int n, m, Kglob;
static vector<vector<int>> adj;
static vector<array<int, LOG>> up;
static vector<int> depth_;
static vector<int> pos; // current student positions

static int lca(int u, int v) {
  if (depth_[u] < depth_[v]) swap(u, v);
  int d = depth_[u] - depth_[v];
  for (int k = 0; k < LOG; ++k)
    if (d >> k & 1) u = up[u][k];
  if (u == v) return u;
  for (int k = LOG - 1; k >= 0; --k)
    if (up[u][k] != up[v][k]) {
      u = up[u][k];
      v = up[v][k];
    }
  return up[u][0];
}

static int distTree(int u, int v) {
  int w = lca(u, v);
  return depth_[u] + depth_[v] - 2 * depth_[w];
}

static int liftUp(int u, int d) {
  for (int k = 0; k < LOG; ++k)
    if (d >> k & 1) u = up[u][k];
  return u;
}

// Node at distance d from u on the path u -> v (0 <= d <= dist(u, v)).
static int jumpToward(int u, int v, int d) {
  int w = lca(u, v);
  int du = depth_[u] - depth_[w];
  if (d <= du) return liftUp(u, d);
  int dv = depth_[v] - depth_[w];
  return liftUp(v, dv - (d - du));
}

void init(int N, vector<int> U, vector<int> V, int M, vector<int> A, int K) {
  n = N;
  m = M;
  Kglob = K;
  adj.assign(n, {});
  for (int i = 0; i < N - 1; ++i) {
    adj[U[i]].push_back(V[i]);
    adj[V[i]].push_back(U[i]);
  }
  up.assign(n, {});
  depth_.assign(n, 0);
  // Iterative DFS from root 0.
  vector<int> parent(n, -1);
  vector<int> order;
  order.reserve(n);
  vector<int> st = {0};
  parent[0] = 0;
  while (!st.empty()) {
    int u = st.back();
    st.pop_back();
    order.push_back(u);
    for (int w : adj[u])
      if (w != parent[u]) {
        parent[w] = u;
        depth_[w] = depth_[u] + 1;
        st.push_back(w);
      }
  }
  for (int u = 0; u < n; ++u) up[u][0] = parent[u];
  for (int k = 1; k < LOG; ++k)
    for (int u = 0; u < n; ++u) up[u][k] = up[up[u][k - 1]][k - 1];
  pos = A;
}

long long minimum_instructions(int X) {
  long long cost = distTree(pos[0], X);
  pos[0] = X;
  for (int j = 1; j < m; ++j) {
    int d = distTree(pos[j], pos[j - 1]);
    if (d <= Kglob) break; // student j stays -> all later students stay too
    cost += d - Kglob;
    pos[j] = jumpToward(pos[j], pos[j - 1], d - Kglob);
  }
  return cost;
}
