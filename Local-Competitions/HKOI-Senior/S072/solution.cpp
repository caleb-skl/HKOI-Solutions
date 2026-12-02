// S072 Partners
// Member m needs skill m; member i provides skill a_i. A group is
// valid iff every member has a provider inside the group. Peeling
// members whose skill is provided by nobody remaining (in-degree 0
// in the functional graph i -> a_i) removes exactly the members
// that can belong to no valid group; the survivors form the largest
// valid group (the nodes on directed cycles of the graph).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> a(N + 1);
	vector<int> indeg(N + 1, 0);
	for (int i = 1; i <= N; i++) {
		cin >> a[i];
		if (1 <= a[i] && a[i] <= N) indeg[a[i]]++;
	}
	queue<int> q;
	vector<char> dead(N + 1, 0);
	for (int i = 1; i <= N; i++) if (indeg[i] == 0) q.push(i);
	int removed = 0;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		dead[u] = 1;
		removed++;
		int v = a[u];
		if (1 <= v && v <= N && !dead[v] && --indeg[v] == 0) q.push(v);
	}
	cout << (N - removed) << "\n";
	return 0;
}
