// S083 Storage Box
// Book A covers book B iff their open x-intervals overlap with
// positive length and A.y1 >= B.y2 (a vertical segment from A's
// bottom edge to B's top edge that does not cross B; intervening
// books do not block, touching counts, corner-only contact does
// not). To uncover K, exactly the ancestors of K in this cover DAG
// must be removed - each ancestor must go before the books it
// covers can be uncovered - and removing them in a topological
// order (coverers first) suffices.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> x1(N), y1(N), x2(N), y2(N);
	for (int i = 0; i < N; i++) cin >> x1[i] >> y1[i] >> x2[i] >> y2[i];
	int K;
	cin >> K;
	--K;
	// covers[a][b]: a covers b
	vector<vector<int>> coverers(N); // coverers[b] = books covering b
	vector<vector<int>> covers(N);   // covers[a] = books a covers
	for (int a = 0; a < N; a++)
		for (int b = 0; b < N; b++) {
			if (a == b) continue;
			long long lo = max(x1[a], x1[b]), hi = min(x2[a], x2[b]);
			if (lo < hi && y1[a] >= y2[b]) {
				coverers[b].push_back(a);
				covers[a].push_back(b);
			}
		}
	// ancestors of K (books that must be removed)
	vector<char> anc(N, 0);
	vector<int> stack = {K};
	anc[K] = 1;
	while (!stack.empty()) {
		int u = stack.back(); stack.pop_back();
		for (int a : coverers[u]) if (!anc[a]) { anc[a] = 1; stack.push_back(a); }
	}
	anc[K] = 0;
	// topological order of the ancestor subgraph, coverers first:
	// Kahn from books with no coverers inside the set.
	vector<int> indeg(N, 0);
	for (int u = 0; u < N; u++) if (anc[u])
		for (int a : coverers[u]) if (anc[a]) indeg[u]++;
	queue<int> qq;
	for (int u = 0; u < N; u++) if (anc[u] && indeg[u] == 0) qq.push(u);
	vector<int> seq;
	while (!qq.empty()) {
		int u = qq.front(); qq.pop();
		seq.push_back(u);
		for (int b : covers[u]) if (anc[b] && --indeg[b] == 0) qq.push(b);
	}
	cout << seq.size() << "\n";
	if (seq.empty()) {
		cout << "none\n";
	} else {
		for (size_t i = 0; i < seq.size(); i++) {
			if (i) cout << ' ';
			cout << seq[i] + 1;
		}
		cout << "\n";
	}
	return 0;
}
