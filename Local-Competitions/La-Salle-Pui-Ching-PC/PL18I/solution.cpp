// PL18I Infection
// Find the lexicographically smallest valid (connected
// prefix) ordering strictly greater than A. Any
// frontier vertex can be appended and the rest can
// always be completed (a remainder component with no
// edge to the connected infected set would disconnect
// the graph), and completing greedily with the smallest
// frontier vertex gives the smallest completion. So:
// scan the pivot position k from the right, maintaining
// the frontier of the prefix set A_1..A_{k-1} under
// deletions (each vertex keeps a count of neighbours
// inside the set); the rightmost k whose frontier
// contains a vertex > A_k gives the answer.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<vector<int>> adj(N + 1);
	for (int i = 0; i < M; i++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	vector<int> A(N + 1);
	for (int i = 1; i <= N; i++) cin >> A[i];
	if (N == 1) { cout << -1 << "\n"; return 0; }
	vector<int> cnt(N + 1, 0); // neighbours inside current prefix set S
	vector<char> inS(N + 1, 0);
	// S = A_1..A_{N-1} initially (pivot k = N)
	for (int i = 1; i <= N - 1; i++) inS[A[i]] = 1;
	for (int v = 1; v <= N; v++) if (inS[v])
		for (int to : adj[v]) if (!inS[to]) cnt[to]++;
	set<int> frontier;
	for (int v = 1; v <= N; v++) if (!inS[v] && cnt[v] > 0) frontier.insert(v);
	int pivot = -1, pivotVal = -1;
	for (int k = N; k >= 2; k--) {
		auto it = frontier.upper_bound(A[k]);
		if (it != frontier.end()) { pivot = k; pivotVal = *it; break; }
		// shrink S: remove A_{k-1}
		int u = A[k - 1];
		inS[u] = 0;
		// u becomes an outside vertex; its cnt = neighbours still in S
		cnt[u] = 0;
		for (int to : adj[u]) if (inS[to]) cnt[u]++;
		if (cnt[u] > 0) frontier.insert(u);
		for (int to : adj[u]) if (!inS[to] && to != u) {
			if (--cnt[to] == 0) frontier.erase(to);
		}
	}
	vector<int> ans;
	if (pivot < 0) {
		// try k = 1: S empty, any first vertex > A_1 works
		if (A[1] >= N) { cout << -1 << "\n"; return 0; }
		ans.push_back(A[1] + 1);
	} else {
		for (int i = 1; i < pivot; i++) ans.push_back(A[i]);
		ans.push_back(pivotVal);
	}
	// greedy completion: repeatedly take the smallest frontier vertex
	vector<char> used(N + 1, 0);
	vector<int> cnt2(N + 1, 0);
	set<int> fr;
	for (int v : ans) used[v] = 1;
	for (int v : ans) for (int to : adj[v]) if (!used[to] && ++cnt2[to] == 1) fr.insert(to);
	while ((int)ans.size() < N) {
		int v = *fr.begin(); fr.erase(fr.begin());
		ans.push_back(v); used[v] = 1;
		for (int to : adj[v]) if (!used[to] && ++cnt2[to] == 1) fr.insert(to);
	}
	for (int i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << ans[i];
	}
	cout << "\n";
	return 0;
}
