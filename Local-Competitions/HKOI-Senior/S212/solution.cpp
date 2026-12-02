// S212 Super Chat
// Chat i is pinned during [T_i, T_i + dur_i) (dur from price; 0 = never
// pinned). It is visible exactly when at most 2 LATER pinned chats are
// pinned at the same time (the display shows the 3 newest pinned chats).
// Process chats in decreasing purchase time, maintaining a lazy segment
// tree over compressed time coordinates that stores, for every elementary
// segment, the total length whose coverage count by already-inserted
// (later) intervals is 0, 1, 2 or >= 3. For chat i, the invisible time is
// the >= 3 length inside its own pin interval; answer = dur_i - that.
// Then insert chat i's interval and continue.
#include <bits/stdc++.h>
using namespace std;

long long durationOf(long long price) {
	if (price < 25) return 0;
	if (price < 50) return 120;
	if (price < 100) return 300;
	if (price < 250) return 600;
	if (price < 500) return 1800;
	if (price < 1000) return 3600;
	if (price < 1500) return 7200;
	if (price < 2000) return 10800;
	if (price < 2500) return 14400;
	return 18000;
}

struct SegTree {
	struct Node {
		long long len[4] = {0, 0, 0, 0}; // lengths with relative coverage 0,1,2,>=3
		int lazy = 0;
	};
	int n; // number of elementary segments
	vector<Node> t;
	vector<long long> xs; // coordinate boundaries, size n+1
	SegTree(const vector<long long> &coords) {
		xs = coords;
		n = (int)xs.size() - 1;
		t.resize(4 * max(1, n));
		if (n > 0) build(1, 0, n - 1);
	}
	void build(int v, int l, int r) {
		if (l == r) { t[v].len[0] = xs[l + 1] - xs[l]; return; }
		int m = (l + r) / 2;
		build(2 * v, l, m);
		build(2 * v + 1, m + 1, r);
		pull(v);
	}
	void apply(int v, int add) {
		Node &nd = t[v];
		long long nl[4] = {0, 0, 0, 0};
		for (int k = 0; k < 4; k++) nl[min(3, k + add)] += nd.len[k];
		for (int k = 0; k < 4; k++) nd.len[k] = nl[k];
		nd.lazy += add;
	}
	void push(int v) {
		if (t[v].lazy) {
			apply(2 * v, t[v].lazy);
			apply(2 * v + 1, t[v].lazy);
			t[v].lazy = 0;
		}
	}
	void pull(int v) {
		for (int k = 0; k < 4; k++) t[v].len[k] = t[2 * v].len[k] + t[2 * v + 1].len[k];
	}
	void update(int v, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) { apply(v, 1); return; }
		push(v);
		int m = (l + r) / 2;
		update(2 * v, l, m, ql, qr);
		update(2 * v + 1, m + 1, r, ql, qr);
		pull(v);
	}
	void update(int l, int r) { if (l <= r && n > 0) update(1, 0, n - 1, l, r); }
	void query(int v, int l, int r, int ql, int qr, long long out[4]) {
		if (qr < l || r < ql) return;
		if (ql <= l && r <= qr) {
			for (int k = 0; k < 4; k++) out[k] += t[v].len[k];
			return;
		}
		push(v);
		int m = (l + r) / 2;
		query(2 * v, l, m, ql, qr, out);
		query(2 * v + 1, m + 1, r, ql, qr, out);
	}
	// total length in [ql, qr] (segment indices) with coverage >= 3
	long long queryGe3(int l, int r) {
		long long out[4] = {0, 0, 0, 0};
		if (l <= r && n > 0) query(1, 0, n - 1, l, r, out);
		return out[3];
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long K;
	cin >> K;
	vector<long long> T(N), dur(N);
	vector<long long> coords;
	coords.reserve(2 * N);
	for (int i = 0; i < N; i++) {
		long long p;
		cin >> T[i] >> p;
		dur[i] = durationOf(p);
		if (dur[i] > 0) {
			coords.push_back(T[i]);
			coords.push_back(T[i] + dur[i]);
		}
	}
	sort(coords.begin(), coords.end());
	coords.erase(unique(coords.begin(), coords.end()), coords.end());
	SegTree st(coords);
	vector<long long> ans(N, 0);
	for (int i = N - 1; i >= 0; i--) {
		if (dur[i] == 0) { ans[i] = 0; continue; }
		int l = lower_bound(coords.begin(), coords.end(), T[i]) - coords.begin();
		int r = lower_bound(coords.begin(), coords.end(), T[i] + dur[i]) - coords.begin() - 1;
		long long invisible = st.queryGe3(l, r);
		ans[i] = dur[i] - invisible;
		st.update(l, r);
	}
	for (int i = 0; i < N; i++) cout << ans[i] << '\n';
	return 0;
}
