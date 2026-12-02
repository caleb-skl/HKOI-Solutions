// NP2102 - Insertion Sort (sort)
// The given insertion sort swaps only on strict <, so
// it is stable: the final position of the element at x
// is 1 + #{i : a_i < a_x} + #{i < x : a_i = a_x}.
// n <= 8000, Q <= 2e5, at most 5000 updates.
// Maintain a Fenwick tree over compressed values (all
// initial values and all update values, read offline)
// for the "less than" count, and for each distinct
// value a sorted vector of the positions holding it
// for the "equal and before" count. Updates move one
// position between two value classes.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
	int n;
	vector<int> bit;
	Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
	void add(int idx, int delta) {
		for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
	}
	int sumPrefix(int idx) const {
		int s = 0;
		for (; idx > 0; idx -= idx & -idx) s += bit[idx];
		return s;
	}
};

struct Op { int type, x; long long v; };

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("sort.in", "r", stdin)) return 0;
	freopen("sort.out", "w", stdout);
	int n, Q;
	if (!(cin >> n >> Q)) return 0;
	vector<long long> a(n + 1);
	vector<long long> allVals;
	for (int i = 1; i <= n; i++) { cin >> a[i]; allVals.push_back(a[i]); }
	vector<Op> ops;
	ops.reserve(Q);
	for (int i = 0; i < Q; i++) {
		int t; cin >> t;
		if (t == 1) {
			int x; long long v;
			cin >> x >> v;
			ops.push_back({1, x, v});
			allVals.push_back(v);
		} else {
			int x; cin >> x;
			ops.push_back({2, x, 0});
		}
	}
	sort(allVals.begin(), allVals.end());
	allVals.erase(unique(allVals.begin(), allVals.end()), allVals.end());
	int V = (int)allVals.size();
	auto comp = [&](long long v) {
		return (int)(lower_bound(allVals.begin(), allVals.end(), v) - allVals.begin()) + 1;
	};
	Fenwick ft(V);
	vector<vector<int>> pos(V + 1);
	for (int i = 1; i <= n; i++) {
		int c = comp(a[i]);
		ft.add(c, 1);
		pos[c].push_back(i); // i increasing, so sorted
	}
	for (auto& op : ops) {
		if (op.type == 1) {
			int x = op.x;
			long long v = op.v;
			if (a[x] == v) continue;
			int co = comp(a[x]), cn = comp(v);
			ft.add(co, -1);
			ft.add(cn, 1);
			auto& vo = pos[co];
			vo.erase(lower_bound(vo.begin(), vo.end(), x));
			auto& vn = pos[cn];
			vn.insert(lower_bound(vn.begin(), vn.end(), x), x);
			a[x] = v;
		} else {
			int x = op.x;
			int c = comp(a[x]);
			int less = ft.sumPrefix(c - 1);
			const auto& vc = pos[c];
			int eqBefore = (int)(lower_bound(vc.begin(), vc.end(), x) - vc.begin());
			cout << (1 + less + eqBefore) << "\n";
		}
	}
	return 0;
}
