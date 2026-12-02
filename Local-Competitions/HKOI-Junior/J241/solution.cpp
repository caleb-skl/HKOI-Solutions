// J241 Watermelon Game: simulate the drops. A fruit's resting bottom
// is the maximum skyline height over its span (segment tree with range
// max query and range assign). It merges with a same-size fruit F iff
// F's top is exactly the resting height with overlapping span (it lands
// on F), or F sits in an immediately adjacent column range with its
// top above the resting bottom (side contact during the fall). Answer
// Yes iff the first merge happens exactly at step N.
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
	int n;
	vector<long long> mx, lz;
	SegTree(int n = 0) { init(n); }
	void init(int n_) { n = n_; mx.assign(4 * n + 4, 0); lz.assign(4 * n + 4, -1); }
	void push(int node) {
		if (lz[node] >= 0) {
			for (int ch : {node << 1, node << 1 | 1}) { mx[ch] = lz[node]; lz[ch] = lz[node]; }
			lz[node] = -1;
		}
	}
	long long query(int node, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return 0;
		if (ql <= l && r <= qr) return mx[node];
		push(node);
		int mid = (l + r) / 2;
		return max(query(node << 1, l, mid, ql, qr), query(node << 1 | 1, mid + 1, r, ql, qr));
	}
	long long query(int l, int r) { return r < l ? 0 : query(1, 0, n - 1, l, r); }
	void update(int node, int l, int r, int ql, int qr, long long v) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) { mx[node] = v; lz[node] = v; return; }
		push(node);
		int mid = (l + r) / 2;
		update(node << 1, l, mid, ql, qr, v);
		update(node << 1 | 1, mid + 1, r, ql, qr, v);
		mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
	}
	void update(int l, int r, long long v) { if (l <= r) update(1, 0, n - 1, l, r, v); }
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int W, T, N;
	if (!(cin >> W >> T >> N)) return 0;
	SegTree st(W);
	// same-size fruit indexes:
	// side[L][Fx] = max Fy among size-L fruits with left edge Fx
	// tops[L][Fy] = ordered set of Fx among size-L fruits with bottom Fy
	unordered_map<long long, long long> sideMax;
	unordered_map<int, map<long long, set<int>>> tops;
	auto key2 = [&](int L, int x) { return (long long)L * (W + 1LL) + x; };
	int firstMerge = -1;
	for (int step = 1; step <= N; step++) {
		int L, X;
		cin >> L >> X;
		if (firstMerge != -1) continue; // game already over; still consume input
		long long y = st.query(X, X + L - 1);
		bool merge = false;
		// support contact: same-size fruit with top == y, span overlapping
		auto itT = tops.find(L);
		if (itT != tops.end()) {
			auto itY = itT->second.find(y - L);
			if (y >= L && itY != itT->second.end()) {
				auto itX = itY->second.lower_bound(X - L + 1);
				if (itX != itY->second.end() && *itX <= X + L - 1) merge = true;
			}
		}
		// side contact: adjacent column ranges, top above y
		if (!merge) {
			auto chk = [&](int fx) {
				if (fx < 0 || fx > W - L) return false;
				auto it = sideMax.find(key2(L, fx));
				return it != sideMax.end() && it->second + L > y;
			};
			if (chk(X + L) || chk(X - L)) merge = true;
		}
		if (merge) { firstMerge = step; continue; }
		// place the fruit
		st.update(X, X + L - 1, y + L);
		long long k = key2(L, X);
		auto it = sideMax.find(k);
		if (it == sideMax.end() || y > it->second) sideMax[k] = y;
		tops[L][y].insert(X);
	}
	cout << (firstMerge == N ? "Yes\n" : "No\n");
	return 0;
}
