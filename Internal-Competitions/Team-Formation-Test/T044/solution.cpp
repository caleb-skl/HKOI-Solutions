// T044 A Bomb Too Far: for every node, the sum of distances to all marked
// nodes in a tree; output any maximiser and its sum. Rerooting DP.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<vector<int>> adj(N + 1);
	for (int i = 0; i < N - 1; i++) {
		int A, B;
		cin >> A >> B;
		adj[A].push_back(B);
		adj[B].push_back(A);
	}
	vector<char> marked(N + 1, 0);
	for (int i = 0; i < M; i++) {
		int L;
		cin >> L;
		marked[L] = 1;
	}
	vector<int> parent(N + 1, 0), order;
	order.reserve(N);
	vector<int> st = {1};
	parent[1] = -1;
	while (!st.empty()) {
		int v = st.back(); st.pop_back();
		order.push_back(v);
		for (int to : adj[v]) if (to != parent[v]) {
			parent[to] = v;
			st.push_back(to);
		}
	}
	vector<long long> cnt(N + 1, 0), down(N + 1, 0), S(N + 1, 0);
	for (int i = N - 1; i >= 0; i--) {
		int v = order[i];
		cnt[v] = marked[v] ? 1 : 0;
		for (int to : adj[v]) if (to != parent[v]) {
			cnt[v] += cnt[to];
			down[v] += down[to] + cnt[to];
		}
	}
	long long total = cnt[1];
	S[1] = down[1];
	for (int i = 0; i < N; i++) {
		int v = order[i];
		for (int to : adj[v]) if (to != parent[v]) {
			S[to] = S[v] + (total - 2 * cnt[to]);
		}
	}
	int best = 1;
	for (int v = 2; v <= N; v++) if (S[v] > S[best]) best = v;
	cout << best << ' ' << S[best] << "\n";
	return 0;
}
