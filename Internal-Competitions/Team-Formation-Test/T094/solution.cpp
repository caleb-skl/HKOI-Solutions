// T094 Medical Laboratories
// Total cost = sum over nodes v of w_v * C(cnt_v, 2), cnt_v = chosen leaves
// in v's subtree. Tree knapsack (iterative post-order): merge children,
// adding w_v * t * s for pairs split across two children. Per (node,
// child, t) the split given to that child is stored (int16) so an optimal
// leaf set can be reconstructed top-down.
#include <bits/stdc++.h>
using namespace std;
const long long INF = (long long)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	if (!(cin >> N >> K)) return 0;
	vector<vector<int>> children(N + 1);
	vector<long long> wgt(N + 1, 0);
	vector<char> isChild(N + 1, 0);
	string line;
	getline(cin, line);
	for (int i = 1; i <= N; i++) {
		getline(cin, line);
		while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
		if (line.empty()) { i--; continue; }
		stringstream ss(line);
		vector<long long> nums;
		long long x;
		while (ss >> x) nums.push_back(x);
		int m = (int)nums[0];
		for (int j = 0; j < m; j++) {
			int c = (int)nums[1 + j];
			children[i].push_back(c);
			isChild[c] = 1;
		}
		if ((int)nums.size() > m + 1) wgt[i] = nums[m + 1];
	}
	int root = 1;
	for (int i = 1; i <= N; i++) if (!isChild[i]) { root = i; break; }

	// post-order
	vector<int> order;
	order.reserve(N);
	vector<int> st{root};
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		order.push_back(v);
		for (int c : children[v]) st.push_back(c);
	}
	vector<int> leafCnt(N + 1, 0), capv(N + 1, 0);
	vector<vector<long long>> dp(N + 1);
	vector<vector<vector<short>>> pick(N + 1);
	for (int oi = N - 1; oi >= 0; oi--) {
		int v = order[oi];
		if (children[v].empty()) {
			leafCnt[v] = 1;
			capv[v] = min(1, K);
			dp[v] = {0, 0};
			continue;
		}
		int tot = 0;
		for (int c : children[v]) { tot += leafCnt[c]; if (tot > K) tot = K; }
		leafCnt[v] = tot;
		int cap = tot;
		capv[v] = cap;
		vector<long long> cur(cap + 1, INF);
		cur[0] = 0;
		int curMax = 0;
		pick[v].assign(children[v].size(), {});
		for (size_t ci = 0; ci < children[v].size(); ci++) {
			int c = children[v][ci];
			int cmax = capv[c];
			vector<long long> nxt(cap + 1, INF);
			vector<short> pk(cap + 1, -1);
			for (int t = 0; t <= curMax; t++) if (cur[t] < INF) {
				for (int s = 0; s <= cmax && t + s <= cap; s++) if (dp[c][s] < INF) {
					long long val = cur[t] + dp[c][s] + wgt[v] * (long long)t * s;
					if (val < nxt[t + s]) { nxt[t + s] = val; pk[t + s] = (short)s; }
				}
			}
			pick[v][ci] = move(pk);
			cur = move(nxt);
			curMax = min(cap, curMax + cmax);
			dp[c].clear(); dp[c].shrink_to_fit();
		}
		dp[v] = move(cur);
	}
	if (leafCnt[root] < K || dp[root][K] >= INF) { cout << -1 << "\n"; return 0; }
	cout << dp[root][K] << "\n";
	vector<int> answer;
	vector<pair<int, int>> stack2{{root, K}};
	while (!stack2.empty()) {
		auto [v, t] = stack2.back(); stack2.pop_back();
		if (children[v].empty()) {
			if (t == 1) answer.push_back(v);
			continue;
		}
		int rem = t;
		vector<pair<int, int>> subs;
		for (int ci = (int)children[v].size() - 1; ci >= 0; ci--) {
			int s = pick[v][ci][rem];
			subs.push_back({children[v][ci], s});
			rem -= s;
		}
		for (auto& p : subs) stack2.push_back(p);
	}
	sort(answer.begin(), answer.end());
	for (int i = 0; i < (int)answer.size(); i++) {
		if (i) cout << ' ';
		cout << answer[i];
	}
	cout << "\n";
	return 0;
}
