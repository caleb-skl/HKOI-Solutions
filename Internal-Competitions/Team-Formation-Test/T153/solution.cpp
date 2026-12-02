// T153 Congressman Lee Sin
// Destroy roads of minimum total length so every remaining component
// has at most C cities == keep roads of maximum total length with all
// kept components of size <= C. (A heaviest-first greedy is wrong:
// path of 5, C = 3, lengths 5,6,6,5 — greedy keeps 12, optimum 16.)
// Tree DP: dp[v][s] = maximum kept length inside v's subtree when the
// component containing v has size s. Children are merged knapsack
// style: cut the edge (child's component closes at its best size) or
// keep it (component sizes add, gain the edge length). Answer is the
// total length minus the best dp[root][s]. O(N * C) worst case.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, C;
	if (!(cin >> N >> C)) return 0;
	vector<vector<pair<int, long long>>> adj(N);
	long long total = 0;
	for (int i = 0; i < N - 1; i++) {
		int a, b; long long l;
		cin >> a >> b >> l; --a; --b;
		adj[a].push_back({b, l});
		adj[b].push_back({a, l});
		total += l;
	}
	if (N == 1) { cout << 0 << "\n"; return 0; }
	// iterative DFS order
	vector<int> parent(N, -1), order;
	order.reserve(N);
	vector<int> st = {0};
	parent[0] = -2;
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		order.push_back(v);
		for (auto [to, l] : adj[v]) if (to != parent[v]) {
			if (parent[to] == -1) { parent[to] = v; st.push_back(to); }
		}
	}
	const long long NEG = -4e18;
	vector<vector<long long>> dp(N);
	vector<int> sz(N, 1);
	for (int oi = N - 1; oi >= 0; oi--) {
		int v = order[oi];
		int lim = min(sz[v], C);
		vector<long long> cur(lim + 1, NEG);
		cur[1] = 0;
		int curMax = 1;
		for (auto [to, l] : adj[v]) if (to != parent[v]) {
			long long bestChild = NEG;
			for (int t = 1; t < (int)dp[to].size(); t++) bestChild = max(bestChild, dp[to][t]);
			int childLim = (int)dp[to].size() - 1;
			int newMax = min(C, curMax + childLim);
			vector<long long> nxt(newMax + 1, NEG);
			for (int s = 1; s <= curMax; s++) if (cur[s] != NEG) {
				// cut edge v-to
				nxt[s] = max(nxt[s], cur[s] + bestChild);
				// keep edge v-to, child's component of size t joins
				for (int t = 1; t <= childLim && s + t <= C; t++) {
					if (dp[to][t] == NEG) continue;
					nxt[s + t] = max(nxt[s + t], cur[s] + dp[to][t] + l);
				}
			}
			cur.swap(nxt);
			curMax = newMax;
			dp[to].clear(); dp[to].shrink_to_fit();
		}
		dp[v] = move(cur);
	}
	long long best = 0;
	for (int s = 1; s < (int)dp[0].size(); s++) best = max(best, dp[0][s]);
	cout << total - best << "\n";
	return 0;
}
