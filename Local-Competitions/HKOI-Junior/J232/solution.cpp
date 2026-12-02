// J232 Move Pads: a pad moves the player one step in its direction;
// landing on ice slides in a straight line to the first non-ice cell
// (the border is all stone, so a slide always terminates). Hence each
// pad cell has one deterministic successor: a stone cell (the player
// stops) or another pad cell. In this functional graph, find the
// distinct stone cells reachable as terminals from any pad start;
// starts whose paths enter a cycle never stop.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<string> g(N);
	for (int i = 0; i < N; i++) cin >> g[i];
	auto isPad = [&](char c) { return c == 'U' || c == 'D' || c == 'L' || c == 'R'; };
	// per-row / per-column sorted positions of non-ice cells
	vector<vector<int>> rowFree(N), colFree(M);
	for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (g[i][j] != '#') { rowFree[i].push_back(j); colFree[j].push_back(i); }
	// slide: from just-entered ice cell (x, y) moving (dx, dy): the
	// first non-ice cell strictly beyond (x, y) in that direction.
	auto slideExit = [&](int x, int y, int dx, int dy) -> pair<int, int> {
		if (dy == 1) {
			auto& v = rowFree[x];
			int j = *upper_bound(v.begin(), v.end(), y);
			return {x, j};
		}
		if (dy == -1) {
			auto& v = rowFree[x];
			int idx = lower_bound(v.begin(), v.end(), y) - v.begin() - 1;
			return {x, v[idx]};
		}
		if (dx == 1) {
			auto& v = colFree[y];
			int i = *upper_bound(v.begin(), v.end(), x);
			return {i, y};
		}
		auto& v = colFree[y];
		int idx = lower_bound(v.begin(), v.end(), x) - v.begin() - 1;
		return {v[idx], y};
	};
	vector<vector<int>> padId(N, vector<int>(M, -1));
	vector<pair<int, int>> pads;
	for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (isPad(g[i][j])) {
		padId[i][j] = (int)pads.size();
		pads.push_back({i, j});
	}
	int P = pads.size();
	const int STOP = -2;
	vector<int> nxt(P, -3); // next pad id, or STOP with terminal stored separately
	vector<int> term(P, -1); // when nxt == STOP: encoded stone cell x * M + y
	for (int p = 0; p < P; p++) {
		auto [x, y] = pads[p];
		int dx = 0, dy = 0;
		switch (g[x][y]) {
			case 'U': dx = -1; break;
			case 'D': dx = 1; break;
			case 'L': dy = -1; break;
			case 'R': dy = 1; break;
		}
		int nx = x + dx, ny = y + dy;
		pair<int, int> land;
		if (g[nx][ny] == '#') land = slideExit(nx, ny, dx, dy);
		else land = {nx, ny};
		if (g[land.first][land.second] == '.') {
			nxt[p] = STOP;
			term[p] = land.first * M + land.second;
		} else {
			nxt[p] = padId[land.first][land.second];
		}
	}
	// functional graph terminal resolution (iterative, 3 colours)
	vector<char> state(P, 0);
	vector<int> finalTerm(P, -1); // stone cell code, or -1 for cycle
	vector<int> stack;
	for (int s = 0; s < P; s++) {
		if (state[s]) continue;
		int cur = s;
		stack.clear();
		while (true) {
			if (cur == STOP) {
				// the last node on the stack has its own term; handled below
				break;
			}
			if (state[cur] == 2) break;
			if (state[cur] == 1) break; // cycle within this walk or an earlier active one
			state[cur] = 1;
			stack.push_back(cur);
			cur = nxt[cur];
		}
		// resolve the stack backwards
		int resolved = -1; // terminal for the node after the stack top
		if (cur == STOP) {
			// stack top's nxt == STOP: its term is term[stack.back()]
			resolved = term[stack.back()];
		} else if (cur >= 0 && state[cur] == 2) {
			resolved = finalTerm[cur];
		} else {
			resolved = -1; // cycle
		}
		// if the walk entered a cycle inside the stack, nodes before
		// the cycle still resolve to -1, which `resolved` already is.
		for (int i = (int)stack.size() - 1; i >= 0; i--) {
			int node = stack[i];
			if (nxt[node] == STOP) resolved = term[node];
			finalTerm[node] = resolved;
			state[node] = 2;
		}
	}
	vector<char> seenStop((size_t)N * M, 0);
	long long answer = 0;
	for (int p = 0; p < P; p++) if (finalTerm[p] >= 0 && !seenStop[finalTerm[p]]) {
		seenStop[finalTerm[p]] = 1;
		answer++;
	}
	cout << answer << "\n";
	return 0;
}
