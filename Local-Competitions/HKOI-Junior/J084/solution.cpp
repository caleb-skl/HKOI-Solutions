// J084 Who Moved My Cheese: restore the sorted arrangement
// (weights increasing right and down) with adjacent row/column
// swaps. Row swaps move whole rows and column swaps keep every
// piece in its current row, so throughout the process each
// piece's current row is rho(target row) for one fixed
// permutation rho, and its current column is gamma(target col).
// Hence the position is restorable iff all pieces sharing a
// target row currently share one row, and all pieces sharing a
// target column currently share one column. When it is,
// bubble-sort the rows into place, then the columns; each phase
// takes at most N(N-1)/2 swaps, well under the 3,000,000 limit.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<int>> a(N, vector<int>(N));
	vector<int> all;
	all.reserve((size_t)N * N);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			cin >> a[i][j];
			all.push_back(a[i][j]);
		}
	sort(all.begin(), all.end());
	// target position of the t-th smallest (0-indexed): (t/N, t%N)
	unordered_map<int, pair<short, short>> tgt;
	tgt.reserve(all.size() * 2);
	for (int t = 0; t < (int)all.size(); t++) tgt[all[t]] = {t / N, t % N};
	// rho: target row -> current row; gamma: target col -> current col
	vector<int> rho(N, -1), gamma(N, -1);
	bool ok = true;
	for (int i = 0; i < N && ok; i++) {
		for (int j = 0; j < N; j++) {
			auto [tr, tc] = tgt[a[i][j]];
			if (rho[tr] == -1) rho[tr] = i;
			else if (rho[tr] != i) ok = false;
			if (gamma[tc] == -1) gamma[tc] = j;
			else if (gamma[tc] != j) ok = false;
		}
	}
	if (!ok) {
		cout << "No solution\n";
		return 0;
	}
	// rowOf[r] = target row currently sitting in row r; we need
	// the row whose target is r to end in row r.
	vector<int> rowAt(N), colAt(N);
	for (int t = 0; t < N; t++) {
		rowAt[rho[t]] = t;
		colAt[gamma[t]] = t;
	}
	string out;
	out.reserve(1 << 20);
	// bubble rows: bring target row i to position i
	for (int i = 0; i < N; i++) {
		int p = i;
		while (rowAt[p] != i) p++;
		for (int k = p; k > i; k--) {
			out += "R " + to_string(k) + "\n"; // swap rows k-1,k (1-indexed p = k)
			swap(rowAt[k], rowAt[k - 1]);
		}
	}
	for (int i = 0; i < N; i++) {
		int p = i;
		while (colAt[p] != i) p++;
		for (int k = p; k > i; k--) {
			out += "C " + to_string(k) + "\n";
			swap(colAt[k], colAt[k - 1]);
		}
	}
	out += "Z\n";
	cout << out;
	return 0;
}
