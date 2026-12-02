// NP2214 - Data Transmission (transmit)
// Query: min cost chain from s to t in the k-th power of a
// tree (consecutive chain vertices at tree distance <= k),
// cost = sum of v over chain vertices.
//
// Model: project every chain vertex onto the s-t path and
// attribute its selection to that projection (delaying a
// selection to its projection never hurts, and under this
// attribution all distance accounting along the path is
// exact). The walk along the path has state a in [0, k] =
// distance from the current path vertex to the last
// selected vertex. Stepping into a path vertex p with
// pending A = a + 1, one may select nothing (new pending
// A) or select a vertex at exact distance d <= k - A from
// p, paying bestExact[p][d] = min v over all vertices at
// tree distance exactly d from p (rerooting DP) and
// continuing with pending d. Two relays sharing one
// projection can never both be essential (if prev is at
// distance A before the projection and next at distance B
// after it, essentiality of both would need A + dy > k and
// dx + B > k alongside A + dx <= k and dy + B <= k, forcing
// dy > dx and dx > dy), so one selection per projection
// suffices.
//
// A path segment is a (k+1) x (k+1) min-plus matrix;
// segments compose by min-plus multiplication. Binary
// lifting stores only the even levels 2^(2i) (i = 1..8,
// each built by composing four quarter jumps of the
// previous stored level); an odd jump 2^(2i+1) is a stored
// jump applied twice, and jumps of 1-2 edges are applied
// as single steps. This keeps memory around 240 MB.
//
// Queries: lift s and t up to (but not into) their LCA w,
// then join at w. With pendings a', b' measured at the
// children of w on the two sides, the junction cases are:
// (1) no selection at w: (a'+1) + (b'+1) <= k;
// (2) w itself selected: a'+1 <= k and b'+1 <= k, plus v_w;
// (3) one relay at exact distance d >= 1 from w:
//     a'+1+d <= k and b'+1+d <= k, plus bestExact[w][d].
// If t = w (after swapping s, t when s = w), a single full
// step into w with selections allowed, ending at pending
// 0, gives the answer.
#include <bits/stdc++.h>
using namespace std;
const long long INF64 = (long long)4e18;

int Kglob; // = k + 1 matrix dimension

struct Mat {
	long long a[4][4];
	Mat(bool ident = false) {
		for (int i = 0; i < 4; i++)
			for (int j = 0; j < 4; j++)
				a[i][j] = (ident && i == j) ? 0 : INF64;
	}
};
static Mat mulMat(const Mat& A, const Mat& B) {
	Mat C;
	int K = Kglob;
	for (int i = 0; i < K; i++)
		for (int c = 0; c < K; c++) {
			if (A.a[i][c] == INF64) continue;
			long long av = A.a[i][c];
			for (int j = 0; j < K; j++) {
				if (B.a[c][j] == INF64) continue;
				long long v = av + B.a[c][j];
				if (v < C.a[i][j]) C.a[i][j] = v;
			}
		}
	return C;
}

int n, Q, kk;
vector<long long> val;
vector<vector<int>> adj;
vector<array<int, 19>> upT;
vector<int> depthv, parentv;
vector<array<long long, 4>> downDP, upvDP, bestEx;
vector<Mat> jm[9]; // jm[i] = jump of length 2^(2i), i = 1..8

static Mat stepMat(int u) {
	// step from u up to parent[u]; identity if none
	int p = parentv[u];
	if (p == 0) return Mat(true);
	Mat S;
	int K = Kglob;
	for (int a = 0; a < K; a++) {
		int A = a + 1;
		if (A < K) S.a[a][A] = min(S.a[a][A], 0LL); // select nothing
		for (int d = 0; d + A <= kk; d++) {
			long long c = bestEx[p][d];
			if (c < S.a[a][d]) S.a[a][d] = c;
		}
	}
	return S;
}

static void applyVec(long long vec[4], const Mat& M) {
	long long nv[4] = {INF64, INF64, INF64, INF64};
	int K = Kglob;
	for (int b = 0; b < K; b++)
		for (int a = 0; a < K; a++) {
			if (vec[a] == INF64 || M.a[a][b] == INF64) continue;
			nv[b] = min(nv[b], vec[a] + M.a[a][b]);
		}
	for (int i = 0; i < 4; i++) vec[i] = nv[i];
}

int lca(int a, int b) {
	if (depthv[a] < depthv[b]) swap(a, b);
	int diff = depthv[a] - depthv[b];
	for (int j = 0; j < 19; j++) if (diff & (1 << j)) a = upT[a][j];
	if (a == b) return a;
	for (int j = 18; j >= 0; j--)
		if (upT[a][j] != upT[b][j]) { a = upT[a][j]; b = upT[b][j]; }
	return parentv[a];
}

// One jump of length 2^j starting at node cur (cur moves up).
static void applyJump(long long vec[4], int& cur, int j) {
	if (j == 0) {
		applyVec(vec, stepMat(cur));
		cur = upT[cur][0];
	} else if (j == 1) {
		applyVec(vec, stepMat(cur));
		int mid = upT[cur][0];
		applyVec(vec, stepMat(mid));
		cur = upT[cur][1];
	} else if ((j & 1) == 0) {
		int i = j / 2;
		applyVec(vec, jm[i][cur]);
		cur = upT[cur][j];
	} else {
		int i = j / 2; // j = 2i + 1: two jumps of 2^(2i)
		applyVec(vec, jm[i][cur]);
		int mid = upT[cur][2 * i];
		applyVec(vec, jm[i][mid]);
		cur = upT[cur][j];
	}
}

static void liftBy(long long vec[4], int& cur, int dist) {
	for (int j = 0; j < 19; j++)
		if (dist & (1 << j)) applyJump(vec, cur, j);
}

static void initVec(long long vec[4], int x) {
	for (int i = 0; i < 4; i++) vec[i] = INF64;
	vec[0] = val[x];
	for (int d = 1; d <= kk; d++)
		if (bestEx[x][d] != INF64) vec[d] = val[x] + bestEx[x][d];
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("transmit.in", "r", stdin)) return 0;
	freopen("transmit.out", "w", stdout);
	if (!(cin >> n >> Q >> kk)) return 0;
	Kglob = kk + 1;
	val.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> val[i];
	adj.assign(n + 1, {});
	for (int i = 0; i < n - 1; i++) {
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	upT.assign(n + 1, {});
	depthv.assign(n + 1, 0);
	parentv.assign(n + 1, 0);
	vector<int> order;
	order.reserve(n);
	vector<int> stack = {1};
	parentv[1] = 0;
	while (!stack.empty()) {
		int u = stack.back(); stack.pop_back();
		order.push_back(u);
		for (int w : adj[u]) if (w != parentv[u]) {
			parentv[w] = u;
			depthv[w] = depthv[u] + 1;
			stack.push_back(w);
		}
	}
	for (int i = 1; i <= n; i++) upT[i][0] = parentv[i];
	upT[0].fill(0);
	for (int j = 1; j < 19; j++)
		for (int i = 0; i <= n; i++)
			upT[i][j] = upT[ upT[i][j - 1] ][j - 1];
	// downDP: min v at exact distance d within subtree
	downDP.assign(n + 1, {INF64, INF64, INF64, INF64});
	for (int i = n - 1; i >= 0; i--) {
		int u = order[i];
		downDP[u][0] = val[u];
		for (int w : adj[u]) if (w != parentv[u])
			for (int d = 1; d <= kk; d++)
				downDP[u][d] = min(downDP[u][d], downDP[w][d - 1]);
	}
	// upvDP + bestEx
	upvDP.assign(n + 1, {INF64, INF64, INF64, INF64});
	bestEx.assign(n + 1, {INF64, INF64, INF64, INF64});
	for (int i = 0; i < n; i++) {
		int u = order[i];
		for (int d = 0; d <= kk; d++) bestEx[u][d] = min(downDP[u][d], upvDP[u][d]);
		long long b1v[4], b2v[4];
		int b1c[4];
		for (int e = 0; e < 4; e++) { b1v[e] = b2v[e] = INF64; b1c[e] = -1; }
		for (int w : adj[u]) if (w != parentv[u])
			for (int e = 0; e <= kk; e++) {
				long long v = downDP[w][e];
				if (v < b1v[e]) { b2v[e] = b1v[e]; b1v[e] = v; b1c[e] = w; }
				else if (v < b2v[e]) { b2v[e] = v; }
			}
		for (int w : adj[u]) if (w != parentv[u]) {
			for (int d = 1; d <= kk; d++) {
				long long cand = INF64;
				if (d == 1) cand = val[u];
				else {
					cand = upvDP[u][d - 1];
					int e = d - 2;
					long long sib = (b1c[e] == w) ? b2v[e] : b1v[e];
					cand = min(cand, sib);
				}
				upvDP[w][d] = cand;
			}
		}
	}
	downDP.clear(); downDP.shrink_to_fit();
	upvDP.clear(); upvDP.shrink_to_fit();
	// jump matrices
	for (int i = 1; i <= 8; i++) {
		jm[i].assign(n + 1, Mat());
		jm[i][0] = Mat(true);
	}
	for (int u = 1; u <= n; u++) {
		int x0 = u, x1 = upT[x0][0], x2 = upT[x1][0], x3 = upT[x2][0];
		Mat M = stepMat(x0);
		M = mulMat(M, stepMat(x1));
		M = mulMat(M, stepMat(x2));
		M = mulMat(M, stepMat(x3));
		jm[1][u] = M;
	}
	for (int i = 2; i <= 8; i++) {
		int lj = 2 * (i - 1);
		for (int u = 1; u <= n; u++) {
			int m1 = upT[u][lj];
			int m2 = upT[m1][lj];
			int m3 = upT[m2][lj];
			Mat M = mulMat(jm[i - 1][u], jm[i - 1][m1]);
			M = mulMat(M, jm[i - 1][m2]);
			M = mulMat(M, jm[i - 1][m3]);
			jm[i][u] = M;
		}
	}
	// queries
	string out;
	out.reserve(Q * 8);
	for (int qi = 0; qi < Q; qi++) {
		int s, t;
		cin >> s >> t;
		int w = lca(s, t);
		if (s == w) swap(s, t); // now t == w or neither is w
		long long ans;
		if (t == w) {
			long long vec[4];
			initVec(vec, s);
			int cur = s;
			liftBy(vec, cur, depthv[s] - depthv[w] - 1);
			applyVec(vec, stepMat(cur)); // full step into w = t
			ans = vec[0];
		} else {
			long long vecS[4], vecT[4];
			initVec(vecS, s);
			initVec(vecT, t);
			int curS = s, curT = t;
			liftBy(vecS, curS, depthv[s] - depthv[w] - 1);
			liftBy(vecT, curT, depthv[t] - depthv[w] - 1);
			ans = INF64;
			// prefix minima over pendings for the junction cases
			// case 2 and 3 need, per side, min cost with a'+1 <= limit
			auto sideMin = [&](long long vec[4], int maxA) -> long long {
				long long r = INF64;
				for (int a = 0; a <= maxA && a <= kk; a++) r = min(r, vec[a]);
				return r;
			};
			// case 1: no selection at w
			for (int a = 0; a <= kk; a++) if (vecS[a] != INF64)
				for (int b = 0; b <= kk; b++) if (vecT[b] != INF64) {
					if ((a + 1) + (b + 1) <= kk) ans = min(ans, vecS[a] + vecT[b]);
				}
			// case 2: w itself selected
			{
				long long ls = sideMin(vecS, kk - 1), lt = sideMin(vecT, kk - 1);
				if (ls != INF64 && lt != INF64) ans = min(ans, ls + val[w] + lt);
			}
			// case 3: one relay at exact distance d from w
			for (int d = 1; d <= kk; d++) {
				if (bestEx[w][d] == INF64) continue;
				long long ls = sideMin(vecS, kk - 1 - d), lt = sideMin(vecT, kk - 1 - d);
				if (ls != INF64 && lt != INF64) ans = min(ans, ls + bestEx[w][d] + lt);
			}
		}
		out += to_string(ans);
		out += '\n';
	}
	cout << out;
	return 0;
}
