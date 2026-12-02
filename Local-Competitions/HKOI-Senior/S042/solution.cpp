// S042 Teacher's Problem
// Student i must receive a reward before every student who teases
// i: a topological order of the "i before teaser" graph. Kahn's
// algorithm; if not all students can be ordered there is a cycle
// and the answer is "No Solution".
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<int>> adj(N + 1);
	vector<int> indeg(N + 1, 0);
	for (int i = 1; i <= N; i++) {
		int M;
		cin >> M;
		for (int j = 0; j < M; j++) {
			int t;
			cin >> t;
			adj[i].push_back(t); // i before t
			indeg[t]++;
		}
	}
	queue<int> q;
	for (int i = 1; i <= N; i++) if (indeg[i] == 0) q.push(i);
	vector<int> order;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		order.push_back(u);
		for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
	}
	if ((int)order.size() != N) {
		cout << "No Solution\n";
		return 0;
	}
	for (int i = 0; i < N; i++) {
		if (i) cout << ' ';
		cout << order[i];
	}
	cout << "\n";
	return 0;
}
