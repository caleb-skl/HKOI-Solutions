// T121 Erdos Number
// Authors 0..N (0 is Erdos, number 0). A paper with several authors
// makes them all co-authors of each other: an author's number is
// 1 + the minimum number among the other authors of any paper they
// appear in. BFS by increasing number: the first time any author of
// a paper receives a number d, every still-unnumbered author of
// that paper gets d + 1 (that first author is the paper's minimum,
// since numbers are assigned in nondecreasing order). Each paper
// fires at most once, so the total work is O(sum of paper sizes).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<vector<int>> papers(M);
	vector<vector<int>> inPapers(N + 1);
	for (int i = 0; i < M; i++) {
		int a; cin >> a;
		papers[i].resize(a);
		for (int j = 0; j < a; j++) {
			cin >> papers[i][j];
			inPapers[papers[i][j]].push_back(i);
		}
	}
	vector<int> num(N + 1, -1);
	vector<char> fired(M, 0);
	queue<int> q;
	num[0] = 0;
	q.push(0);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int pi : inPapers[u]) {
			if (fired[pi]) continue;
			fired[pi] = 1;
			for (int w : papers[pi]) {
				if (num[w] == -1) {
					num[w] = num[u] + 1;
					q.push(w);
				}
			}
		}
	}
	for (int i = 1; i <= N; i++) {
		if (i > 1) cout << ' ';
		cout << num[i];
	}
	cout << '\n';
	return 0;
}
