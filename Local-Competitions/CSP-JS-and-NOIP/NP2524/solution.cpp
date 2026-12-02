// NP2524 序列詢問 (query)
// For each query (L, R): k_i = max subarray sum over subarrays
// containing i with length in [L, R]; answer = XOR_i (i * k_i)
// with values reduced mod 2^64 (unsigned arithmetic).
// Prefix sums P[0..n]. k_i = max over (u, v), u < i <= v,
// L <= v - u <= R, of P[v] - P[u].
// Case A (v in [i, i+L-1]): D_v = P[v] - min P[u] over
// u in [v-R, v-L] (deque); kA_i = sliding max of D over the
// window (deque).
// Case B (v in [i+L, i+R-1]): sweep i; segment tree over
// j = u in [0, n-R] stores V(j) = P[j+R] - min_{u in [j, i-1]}
// P[u]; a monotone stack of increasing P gives range-assign
// updates V := P[j+R] - P[i-1] on (prev less-or-equal, i-1];
// kB_i = range max over j in [i+L-R, i-1].
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
	int n; // size (power of two)
	vector<long long> mx, mxE, lazy;
	vector<char> has;
	SegTree() {}
	SegTree(const vector<long long>& E) { init(E); }
	void init(const vector<long long>& E) {
		int sz = (int)E.size();
		n = 1;
		while (n < sz) n <<= 1;
		mx.assign(2 * n, LLONG_MIN / 4);
		mxE.assign(2 * n, LLONG_MIN / 4);
		lazy.assign(2 * n, 0);
		has.assign(2 * n, 0);
		for (int i = 0; i < sz; i++) mxE[n + i] = E[i];
		for (int i = n - 1; i >= 1; i--) mxE[i] = max(mxE[2 * i], mxE[2 * i + 1]);
		mx = mxE;
	}
	void apply(int node, long long c) {
		lazy[node] = c;
		has[node] = 1;
		mx[node] = (mxE[node] == LLONG_MIN / 4) ? mxE[node] : mxE[node] - c;
	}
	void push(int node) {
		if (has[node]) {
			apply(2 * node, lazy[node]);
			apply(2 * node + 1, lazy[node]);
			has[node] = 0;
		}
	}
	void rangeAssign(int node, int nl, int nr, int l, int r, long long c) {
		if (r < nl || nr < l) return;
		if (l <= nl && nr <= r) { apply(node, c); return; }
		push(node);
		int mid = (nl + nr) >> 1;
		rangeAssign(2 * node, nl, mid, l, r, c);
		rangeAssign(2 * node + 1, mid + 1, nr, l, r, c);
		mx[node] = max(mx[2 * node], mx[2 * node + 1]);
	}
	void rangeAssign(int l, int r, long long c) {
		if (l > r) return;
		rangeAssign(1, 0, n - 1, l, r, c);
	}
	long long rangeMax(int node, int nl, int nr, int l, int r) {
		if (r < nl || nr < l) return LLONG_MIN / 4;
		if (l <= nl && nr <= r) return mx[node];
		push(node);
		int mid = (nl + nr) >> 1;
		return max(rangeMax(2 * node, nl, mid, l, r),
		           rangeMax(2 * node + 1, mid + 1, nr, l, r));
	}
	long long rangeMax(int l, int r) {
		if (l > r) return LLONG_MIN / 4;
		return rangeMax(1, 0, n - 1, l, r);
	}
};

int main() {
	if (!freopen("query.in", "r", stdin)) return 0;
	if (!freopen("query.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	vector<long long> P(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		long long a; cin >> a;
		P[i] = P[i - 1] + a;
	}
	int q; cin >> q;
	const long long NEG = LLONG_MIN / 4;
	vector<long long> D(n + 1, NEG);
	vector<long long> kA(n + 2, NEG), kB(n + 2, NEG);
	while (q--) {
		int L, R;
		cin >> L >> R;
		// ---- Case A ----
		// D_v for v in [L, n]: min P[u], u in [v-R, v-L]
		{
			deque<int> dq;
			for (int v = 1; v <= n; v++) {
				int add = v - L;
				if (add >= 0) {
					while (!dq.empty() && P[dq.back()] >= P[add]) dq.pop_back();
					dq.push_back(add);
				}
				int lo = v - R;
				while (!dq.empty() && dq.front() < lo) dq.pop_front();
				if (v >= L && !dq.empty()) D[v] = P[v] - P[dq.front()];
				else D[v] = NEG;
			}
			// kA_i = max D_v over v in [i, min(n, i+L-1)]
			deque<int> dq2;
			for (int i = n; i >= 1; i--) {
				while (!dq2.empty() && D[dq2.back()] <= D[i]) dq2.pop_back();
				dq2.push_back(i);
				int hi = i + L - 1;
				while (!dq2.empty() && dq2.front() > hi) dq2.pop_front();
				kA[i] = dq2.empty() ? NEG : D[dq2.front()];
			}
		}
		// ---- Case B ----
		// Segment tree over v in [1, n] (index v-1), E_v = P_v,
		// V(v) = P_v - min_{u in [max(v-R, 0), i-1]} P_u.
		// At step i (cur = i-1), the windows whose minimum drops
		// to P_cur are those with start s in (lambda, cur],
		// lambda = previous position with P < P_cur; in v terms:
		// v in [from + R, cur + R], plus v in [1, R] if from == 0
		// (their start is clamped to 0). from = lambda + 1.
		fill(kB.begin(), kB.end(), NEG);
		if (L < R) {
			vector<long long> E(n);
			for (int v = 1; v <= n; v++) E[v - 1] = P[v];
			SegTree seg(E);
			vector<int> st; // u positions with increasing P
			for (int i = 1; i <= n; i++) {
				int cur = i - 1;
				while (!st.empty() && P[st.back()] >= P[cur]) st.pop_back();
				int from = st.empty() ? 0 : st.back() + 1;
				int lo_v = (from == 0) ? 1 : from + R;
				int hi_v = min(cur + R, n);
				if (lo_v <= hi_v) seg.rangeAssign(lo_v - 1, hi_v - 1, P[cur]);
				st.push_back(cur);
				int ql = i + L, qr = min(n, i + R - 1);
				if (ql <= qr) kB[i] = seg.rangeMax(ql - 1, qr - 1);
			}
		}
		unsigned long long ans = 0;
		for (int i = 1; i <= n; i++) {
			long long ki = max(kA[i], kB[i]);
			unsigned long long term = (unsigned long long)i * (unsigned long long)ki;
			ans ^= term;
		}
		cout << ans << "\n";
	}
	return 0;
}
