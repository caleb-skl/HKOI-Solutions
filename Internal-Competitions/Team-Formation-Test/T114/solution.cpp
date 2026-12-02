// T114 Current Flow
// Every cell points to its highest-pressure neighbour (pressures are
// distinct), or to itself if it is a local peak. Pointers strictly
// increase pressure, so they form a forest rooted at the peaks. All
// queries share one time T: the answer for a start cell is its ancestor
// at distance min(T, depth). A DFS from the roots maintaining the path
// stack answers every cell in O(1): at depth d the T-ancestor is
// stack[d - T] (or the root when d <= T).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, Q;
	long long T;
	if (!(cin >> N >> M >> Q >> T)) return 0;
	int V = N * M;
	vector<int> h(V);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M; j++) cin >> h[i * M + j];
	vector<int> parent(V, -1);
	vector<int> childCount(V, 0);
	const int dr[4] = {-1, 1, 0, 0};
	const int dc[4] = {0, 0, -1, 1};
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			int id = i * M + j;
			int best = id;
			for (int d = 0; d < 4; d++) {
				int ni = i + dr[d], nj = j + dc[d];
				if (ni < 0 || ni >= N || nj < 0 || nj >= M) continue;
				int nid = ni * M + nj;
				if (h[nid] > h[best]) best = nid;
			}
			parent[id] = best;
			if (best != id) childCount[best]++;
		}
	}
	// CSR children
	vector<int> start(V + 1, 0);
	for (int i = 0; i < V; i++) start[i + 1] = start[i] + childCount[i];
	vector<int> children(V, -1);
	vector<int> fillPtr = start;
	for (int i = 0; i < V; i++)
		if (parent[i] != i) children[fillPtr[parent[i]]++] = i;
	// ans[v] = cell id of the T-ancestor
	vector<int> ans(V, -1);
	vector<int> path;
	path.reserve(1024);
	vector<int> itidx(V, 0); // next child index to explore (absolute into children)
	vector<int> stack;
	for (int r = 0; r < V; r++) {
		if (parent[r] != r) continue;
		// iterative DFS from root r
		stack.clear();
		stack.push_back(r);
		itidx[r] = start[r];
		path.clear();
		path.push_back(r);
		ans[r] = r;
		while (!stack.empty()) {
			int u = stack.back();
			if (itidx[u] < start[u + 1]) {
				int v = children[itidx[u]++];
				path.push_back(v);
				long long d = (long long)path.size() - 1;
				ans[v] = (d <= T) ? path[0] : path[d - T];
				stack.push_back(v);
				itidx[v] = start[v];
			} else {
				stack.pop_back();
				path.pop_back();
			}
		}
	}
	for (int i = 0; i < Q; i++) {
		int R, C;
		cin >> R >> C;
		int a = ans[(R - 1) * M + (C - 1)];
		cout << a / M + 1 << ' ' << a % M + 1 << '\n';
	}
	return 0;
}
