// T141 Bytefest
// Choose vertex-disjoint paths (routes), each of total length <= m,
// maximising the sum of happiness h over used edges. (Routes may not
// even share a city, per the statement.)
// Tree DP. For each node v:
//   closed[v] = best gain in v's subtree with no route extending
//               above v;
//   open[v]   = Pareto frontier of (d, g): a route passes through v
//               and extends upward, its length from v down to its far
//               end is d, and the gain inside v's subtree is g.
// At v, each child u contributes stubs (d = x + l_e, delta = g + h_e -
// closed[u]) for its frontier points (x, g). At most one route touches
// v: it can end at v (one stub, needs d <= m), pass through v (two
// stubs from different children, lengths summing <= m), start at v,
// or continue upward (one stub). Frontiers are pruned by dominance
// (shorter and at least as good wins) and by d <= m.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	long long m;
	if (!(cin >> n >> m)) return 0;
	vector<vector<tuple<int, long long, long long>>> adj(n);
	for (int i = 0; i < n - 1; i++) {
		int x, y; long long l, h;
		cin >> x >> y >> l >> h; --x; --y;
		adj[x].push_back({y, l, h});
		adj[y].push_back({x, l, h});
	}
	if (n == 1) { cout << 0 << "\n"; return 0; }
	vector<int> parent(n, -1), order;
	order.reserve(n);
	vector<int> st = {0};
	parent[0] = -2;
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		order.push_back(v);
		for (auto [to, l, h] : adj[v]) if (parent[to] == -1) { parent[to] = v; st.push_back(to); }
	}
	vector<long long> closedVal(n, 0);
	vector<vector<pair<long long, long long>>> frontier(n);
	for (int oi = n - 1; oi >= 0; oi--) {
		int v = order[oi];
		long long base = 0;
		struct Stub { long long len; long long delta; int child; };
		vector<Stub> stubs;
		vector<int> childIds;
		for (auto [to, l, h] : adj[v]) if (to != parent[v]) {
			base += closedVal[to];
			childIds.push_back(to);
			for (auto [x, g] : frontier[to]) {
				long long len = x + l;
				if (len > m) continue;
				stubs.push_back({len, g + h - closedVal[to], to});
			}
			frontier[to].clear(); frontier[to].shrink_to_fit();
		}
		long long bestSingle = LLONG_MIN / 4, bestPair = LLONG_MIN / 4;
		for (auto &s : stubs) bestSingle = max(bestSingle, s.delta);
		if (stubs.size() >= 2) {
			sort(stubs.begin(), stubs.end(), [](const Stub& a, const Stub& b) { return a.len < b.len; });
			int S = stubs.size();
			// prefix top-2 deltas with distinct children
			vector<long long> pD1(S), pD2(S);
			vector<int> pC1(S);
			for (int i = 0; i < S; i++) {
				long long d1 = (i ? pD1[i - 1] : LLONG_MIN / 4), d2 = (i ? pD2[i - 1] : LLONG_MIN / 4);
				int c1 = (i ? pC1[i - 1] : -1);
				if (stubs[i].child == c1) d1 = max(d1, stubs[i].delta);
				else if (stubs[i].delta > d1) { d2 = max(d2, d1); d1 = stubs[i].delta; c1 = stubs[i].child; }
				else d2 = max(d2, stubs[i].delta);
				pD1[i] = d1; pD2[i] = d2; pC1[i] = c1;
			}
			vector<long long> lens(S);
			for (int i = 0; i < S; i++) lens[i] = stubs[i].len;
			for (int i = 0; i < S; i++) {
				long long rem = m - stubs[i].len;
				int j = upper_bound(lens.begin(), lens.end(), rem) - lens.begin() - 1;
				if (j < 0) continue;
				long long partner = (pC1[j] != stubs[i].child) ? pD1[j] : pD2[j];
				if (partner <= LLONG_MIN / 8) continue;
				bestPair = max(bestPair, stubs[i].delta + partner);
			}
		}
		long long best = base;
		if (bestSingle > LLONG_MIN / 8) best = max(best, base + bestSingle);
		if (bestPair > LLONG_MIN / 8) best = max(best, base + bestPair);
		closedVal[v] = best;
		// open frontier: (0, base) plus one stub continuing up
		vector<pair<long long, long long>> pts;
		pts.push_back({0, base});
		for (auto &s : stubs) pts.push_back({s.len, base + s.delta});
		sort(pts.begin(), pts.end(), [](const pair<long long,long long>& a, const pair<long long,long long>& b) {
			return a.first < b.first || (a.first == b.first && a.second > b.second);
		});
		vector<pair<long long, long long>> fr;
		long long maxGain = LLONG_MIN / 4;
		for (auto &p : pts) {
			if (p.second > maxGain) { fr.push_back(p); maxGain = p.second; }
		}
		frontier[v] = move(fr);
	}
	cout << closedVal[0] << "\n";
	return 0;
}
