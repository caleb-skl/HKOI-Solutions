#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	long long M;
	if (!(cin >> N >> M >> K)) return 0;
	vector<vector<int>> adj(N + 1);
	for (long long i = 0; i < M; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	// Greedy by conditional expectations. Let Phi be the expected final
	// number of intra-team enemy pairs if the unplaced students were
	// assigned uniformly at random; Phi starts at M/K. Placing v in team t
	// changes Phi by e_t - d/K, where d is v's number of placed enemies and
	// e_t those in team t. Some team has e_t <= d/K (the e_t sum to d), so
	// choosing such a team never increases Phi, and the final assignment
	// has at most M/K intra-team enemy pairs.
	vector<int> team(N + 1, -1);
	vector<int> cnt(K, 0);
	vector<int> touched;
	vector<char> seen(K, 0);
	for (int v = 1; v <= N; v++) {
		touched.clear();
		for (int u : adj[v]) if (team[u] != -1) {
			if (cnt[team[u]] == 0) touched.push_back(team[u]);
			cnt[team[u]]++;
		}
		int best;
		if ((int)touched.size() < K) {
			for (int t : touched) seen[t] = 1;
			best = 0;
			while (seen[best]) best++;
			for (int t : touched) seen[t] = 0;
		} else {
			best = touched[0];
			for (int t : touched) if (cnt[t] < cnt[best]) best = t;
		}
		team[v] = best;
		for (int t : touched) cnt[t] = 0;
	}
	vector<vector<int>> members(K);
	for (int v = 1; v <= N; v++) members[team[v]].push_back(v);
	for (int t = 0; t < K; t++) {
		for (size_t i = 0; i < members[t].size(); i++) {
			if (i) cout << ' ';
			cout << members[t][i];
		}
		cout << '\n';
	}
	return 0;
}
