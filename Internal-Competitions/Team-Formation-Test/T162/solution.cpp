// T162 Avoiding the Crows
// Maximise, over 4-directional paths from (1,1) to (N,M), the minimum
// Manhattan distance from any path cell to any crow.
// Method: binary search the answer D. For a given D the blocked cells
// are the Manhattan balls of radius D-1 around the crows. By planar
// duality (4-connected paths vs 8-connected obstacles), no path exists
// iff the start or target cell is blocked, or the blocked diamonds
// connect (in the union-find sense) one of the border pairs
// top-left, bottom-right, top-bottom, left-right. Two diamonds are
// 8-connected iff, in (u,v) = (r+c, r-c) coordinates (where a Manhattan
// ball is an axis-aligned square), gap_u + gap_v <= 2 with
// gap = max(0, |delta| - 2(D-1)). Works for N, M up to 1e9, K <= 2000.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
	vector<int> p, r;
	DSU(int n = 0) { init(n); }
	void init(int n) { p.resize(n); r.assign(n, 0); iota(p.begin(), p.end(), 0); }
	int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
	void unite(int a, int b) {
		a = find(a); b = find(b);
		if (a == b) return;
		if (r[a] < r[b]) swap(a, b);
		p[b] = a;
		if (r[a] == r[b]) r[a]++;
	}
	bool same(int a, int b) { return find(a) == find(b); }
};

long long N, M;
int K;
vector<long long> R, C;

bool feasible(long long D) {
	if (D == 0) return true;
	long long rho = D - 1;
	for (int i = 0; i < K; i++) {
		if (llabs(R[i] - 1) + llabs(C[i] - 1) < D) return false; // start blocked
		if (llabs(R[i] - N) + llabs(C[i] - M) < D) return false; // target blocked
	}
	// border nodes: K+0 = top, K+1 = bottom, K+2 = left, K+3 = right
	DSU dsu(K + 4);
	for (int i = 0; i < K; i++) {
		if (R[i] - rho <= 1) dsu.unite(i, K + 0);
		if (R[i] + rho >= N) dsu.unite(i, K + 1);
		if (C[i] - rho <= 1) dsu.unite(i, K + 2);
		if (C[i] + rho >= M) dsu.unite(i, K + 3);
	}
	for (int i = 0; i < K; i++) {
		long long ui = R[i] + C[i], vi = R[i] - C[i];
		for (int j = i + 1; j < K; j++) {
			long long uj = R[j] + C[j], vj = R[j] - C[j];
			long long gu = max(0LL, llabs(ui - uj) - 2 * rho);
			long long gv = max(0LL, llabs(vi - vj) - 2 * rho);
			if (gu + gv <= 2) dsu.unite(i, j);
		}
	}
	int T = K + 0, B = K + 1, L = K + 2, Rt = K + 3;
	if (dsu.same(T, L) || dsu.same(B, Rt) || dsu.same(T, B) || dsu.same(L, Rt)) return false;
	return true;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int k;
	if (!(cin >> N >> M >> k)) return 0;
	K = k;
	R.resize(K); C.resize(K);
	for (int i = 0; i < K; i++) cin >> R[i] >> C[i];
	long long lo = 0, hi = N + M; // lo feasible, hi infeasible (or cap)
	while (lo + 1 < hi) {
		long long mid = lo + (hi - lo) / 2;
		if (feasible(mid)) lo = mid; else hi = mid;
	}
	// hi might itself be feasible if the cap N+M was feasible; handle:
	if (feasible(hi)) lo = hi;
	cout << lo << "\n";
	return 0;
}
