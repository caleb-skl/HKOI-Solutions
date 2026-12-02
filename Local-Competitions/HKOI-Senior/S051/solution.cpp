// S051 Symbolic Links
// Each file links to at most one other file (a functional graph).
// Resolve every node once with memoised walks: following links
// ends either at a file with no outgoing link (the answer) or in
// a cycle (every node on the walk, including those leading into
// the cycle, resolves to "Error").
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	int M;
	cin >> M;
	vector<int> out(N + 1, 0);
	for (int i = 0; i < M; i++) {
		int a, b;
		cin >> a >> b;
		out[a] = b;
	}
	vector<int> ans(N + 1, 0);      // terminal file id, or -1 for Error
	vector<char> state(N + 1, 0);   // 0 unvisited, 2 done (1 = in current walk, tracked by position map)
	vector<int> pos(N + 1, -1);
	vector<int> path;
	for (int s = 1; s <= N; s++) {
		if (state[s] == 2) continue;
		path.clear();
		int cur = s, result = 0;
		while (true) {
			if (cur == 0) { result = path.back(); break; }        // previous node has no link: it is the file
			if (state[cur] == 2) { result = ans[cur]; break; }    // inherit
			if (pos[cur] != -1) { result = -1; break; }           // cycle within this walk
			pos[cur] = (int)path.size();
			path.push_back(cur);
			cur = out[cur];
			if (cur == 0) { result = path.back(); break; }
		}
		// careful: the loop above pushes then advances; if out[path.back()] == 0 the terminal is path.back()
		for (int v : path) { ans[v] = result; state[v] = 2; pos[v] = -1; }
	}
	int Q;
	cin >> Q;
	string outStr;
	for (int i = 0; i < Q; i++) {
		int qq;
		cin >> qq;
		if (ans[qq] == -1) outStr += "Error\n";
		else outStr += to_string(ans[qq]) + "\n";
	}
	cout << outStr;
	return 0;
}
