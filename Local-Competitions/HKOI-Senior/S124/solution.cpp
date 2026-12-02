// S124 Gene Mutation
// The gene is a cycle; we may cut it once, then reorder the chain by
// adjacent swaps into a rotation of 1..N. For cut s and target
// rotation t the cost is the Kendall distance cost(s, t) between the
// linearisation A_s and the rotation T_t. With p(t) = position of
// value t in the input cycle,
//   cost(s, t+1) = cost(s, t) + N - 1 - 2 * ((p(t) - s) mod N).
// Writing D_s = cost(s, t) - 2*s*t removes the 2s term: D evolves by
// range-constant additions ([0, p(t)] gets N-1-2p(t), the rest gets
// -N-1-2p(t)), and min_s cost(s, t) = min_s (D_s + 2*s*t). A sqrt
// decomposition maintains D under range adds; each block keeps the
// lower hull of its lines (slope 2s, intercept D_s) for the min query
// at x = t, which increases monotonically.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF64 = (ll)4e18;

struct Line { ll m, b; ll get(ll x) const { return m * x + b; } };
// true if l2 is unnecessary between l1 and l3 (slopes increasing, min queries)
bool bad(const Line &l1, const Line &l2, const Line &l3) {
	// intersection x-coordinates: x12 = (b2-b1)/(m1-m2), x23 = (b3-b2)/(m2-m3);
	// denominators m1-m2 < 0 and m2-m3 < 0 (slopes increase). l2 is bad iff x12 >= x23.
	__int128 left = (__int128)(l2.b - l1.b) * (l2.m - l3.m);
	__int128 right = (__int128)(l3.b - l2.b) * (l1.m - l2.m);
	return left >= right;
}

struct Block {
	int l, r; // index range [l, r)
	ll lazy = 0;
	vector<Line> hull;
	int ptr = 0;
	void build(const vector<ll> &D) {
		hull.clear();
		for (int i = r - 1; i >= l; i--) { // decreasing slopes: correct order for increasing x
			Line nl{2LL * i, D[i]};
			while (hull.size() >= 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], nl)) hull.pop_back();
			hull.push_back(nl);
		}
		ptr = 0;
	}
	ll query(ll x) { // min over lines at x; x nondecreasing between builds
		while (ptr + 1 < (int)hull.size() && hull[ptr + 1].get(x) <= hull[ptr].get(x)) ptr++;
		return hull[ptr].get(x) + lazy;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> c(N);
	for (int i = 0; i < N; i++) { cin >> c[i]; --c[i]; }
	if (N <= 2) { cout << 0 << "\n"; return 0; }
	vector<int> p(N);
	for (int i = 0; i < N; i++) p[c[i]] = i;
	// D_s at t = 0 is inv(A_s); rotation step: inv changes by (N-1-x) - x
	vector<ll> D(N);
	{
		vector<int> bit(N + 1, 0);
		auto add = [&](int i, int d) { for (i++; i <= N; i += i & -i) bit[i] += d; };
		auto sum = [&](int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += bit[i]; return s; };
		ll inv = 0;
		for (int i = N - 1; i >= 0; i--) { inv += sum(c[i] - 1); add(c[i], 1); }
		D[0] = inv;
		for (int s = 0; s + 1 < N; s++) D[s + 1] = D[s] + (ll)(N - 1 - c[s]) - c[s];
	}
	int B = 350;
	int nb = (N + B - 1) / B;
	vector<Block> blocks(nb);
	for (int b = 0; b < nb; b++) {
		blocks[b].l = b * B;
		blocks[b].r = min(N, (b + 1) * B);
		blocks[b].build(D);
	}
	auto rangeAdd = [&](int l, int r, ll v) { // [l, r)
		if (l >= r) return;
		int bl = l / B, br = (r - 1) / B;
		for (int b = bl; b <= br; b++) {
			Block &blk = blocks[b];
			if (l <= blk.l && blk.r <= r) {
				blk.lazy += v;
			} else {
				for (int i = blk.l; i < blk.r; i++) D[i] += blk.lazy;
				blk.lazy = 0;
				for (int i = max(l, blk.l); i < min(r, blk.r); i++) D[i] += v;
				blk.build(D);
			}
		}
	};
	auto globalMin = [&](ll x) {
		ll best = INF64;
		for (auto &blk : blocks) best = min(best, blk.query(x));
		return best;
	};
	ll ans = globalMin(0);
	for (int t = 0; t + 1 < N; t++) {
		int pt = p[t];
		rangeAdd(0, pt + 1, (ll)N - 1 - 2LL * pt);
		rangeAdd(pt + 1, N, (ll)-N - 1 - 2LL * pt);
		ans = min(ans, globalMin(t + 1));
	}
	cout << ans << "\n";
	return 0;
}
