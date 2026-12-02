#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int N;
vector<vector<char>> tree; // 1-indexed (x, y), 1<=y<=x<=N

inline int idx(int x, int y) { return x * (N + 2) + y; }

// value of cell (x,y) in a grid where isTree(x,y) gives tree status:
// 0 if trap (both children trees), INF if row N, else 1 + max over free children.
template <typename IsTree, typename Val>
int cellValue(int x, int y, IsTree isTree, Val val) {
	if (x == N) return INF;
	bool t1 = isTree(x + 1, y), t2 = isTree(x + 1, y + 1);
	if (t1 && t2) return 0;
	int best = -1;
	if (!t1) best = max(best, val(x + 1, y));
	if (!t2) best = max(best, val(x + 1, y + 1));
	if (best >= INF) return INF;
	return best + 1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	tree.assign(N + 2, vector<char>(N + 2, 0));
	for (int x = 1; x <= N; x++)
		for (int y = 1; y <= x; y++) { int a; cin >> a; tree[x][y] = (char)a; }
	int Q; cin >> Q;
	vector<int> K(Q);
	int maxK = 0;
	for (int i = 0; i < Q; i++) { cin >> K[i]; maxK = max(maxK, K[i]); }
	vector<int> answer(Q, -2);

	int SZ = (N + 2) * (N + 2);
	vector<int> B0(SZ, INF);
	auto isTree0 = [&](int x, int y) { return (bool)tree[x][y]; };
	for (int x = N; x >= 1; x--)
		for (int y = 1; y <= x; y++) {
			if (tree[x][y]) { B0[idx(x, y)] = INF; continue; }
			B0[idx(x, y)] = cellValue(x, y, isTree0, [&](int cx, int cy) { return B0[idx(cx, cy)]; });
		}
	// K = 0 queries: pure no-spell value
	for (int i = 0; i < Q; i++)
		if (K[i] == 0) answer[i] = B0[idx(1, 1)] >= INF ? -1 : B0[idx(1, 1)];
	if (maxK == 0) {
		for (int i = 0; i < Q; i++) { if (i) cout << ' '; cout << answer[i]; }
		cout << '\n';
		return 0;
	}
	// bestCast[p] = min over processed triangles Delta (p not in Delta) of B_Delta(p)
	vector<int> bestCast = B0;
	vector<int> BD(SZ, INF); // scratch for B_Delta on the ancestor region
	vector<int> queriesAtK(maxK + 1, 0);
	for (int k : K) if (k > 0) queriesAtK[k] = 1;
	auto runADP = [&](int kq) {
		vector<int> A(SZ, INF);
		for (int x = N; x >= 1; x--)
			for (int y = 1; y <= x; y++) {
				if (tree[x][y]) { A[idx(x, y)] = INF; continue; }
				int base = cellValue(x, y, isTree0, [&](int cx, int cy) { return A[idx(cx, cy)]; });
				// options: move (base, computed with A) or cast now (bestCast)
				A[idx(x, y)] = min(bestCast[idx(x, y)], base);
			}
		int ans = A[idx(1, 1)];
		for (int i = 0; i < Q; i++) if (K[i] == kq) answer[i] = ans >= INF ? -1 : ans;
	};
	// process triangles grouped by size
	for (int k = 1; k <= maxK; k++) {
		for (int r = 1; r + k - 1 <= N; r++) {
			for (int c = 1; c <= r; c++) {
				int rbot = r + k - 1;
				auto inDelta = [&](int x, int y) {
					return x >= r && x <= rbot && y >= c && y <= c + (x - r);
				};
				// ancestor region rows 1..rbot; per row the y-range:
				for (int x = rbot; x >= 1; x--) {
					int yLo = max(1, x - rbot + c);
					int yHi = min(x, c + k - 1);
					for (int y = yLo; y <= yHi; y++) {
						if (inDelta(x, y) || tree[x][y]) continue;
						// region membership: cone(p) meets Delta (y-range already ensures it)
						auto isTreeD = [&](int cx, int cy) { return (bool)tree[cx][cy] || inDelta(cx, cy); };
						int v = cellValue(x, y, isTreeD, [&](int cx, int cy) {
							if (inDelta(cx, cy)) return INF; // tree, never queried
							int yyLo = max(1, cx - rbot + c);
							int yyHi = min(cx, c + k - 1);
							if (cy >= yyLo && cy <= yyHi && !tree[cx][cy]) return BD[idx(cx, cy)];
							return B0[idx(cx, cy)];
						});
						BD[idx(x, y)] = v;
						if (v < bestCast[idx(x, y)]) bestCast[idx(x, y)] = v;
					}
				}
			}
		}
		if (queriesAtK[k]) runADP(k);
	}
	for (int i = 0; i < Q; i++) { if (i) cout << ' '; cout << answer[i]; }
	cout << '\n';
	return 0;
}
