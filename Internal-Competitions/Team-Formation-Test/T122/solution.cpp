// T122 CD8+ Count
// A sub-interval [l, r] (hours) is stable iff the sums of (viral - CD8)
// over it is 0, i.e. iff the prefix sums P[l-1] and P[r] are equal.
// Query [L, R] = number of equal pairs among P[L-1..R].
// Block precomputation over the prefix array: F[i][j] = equal-pair count
// over whole blocks i..j (one sweep per left block). A query combines F
// for the middle blocks with the <= 2B edge elements, whose middle counts
// come from per-value position lists via binary search.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N;
	if (!(cin >> N)) return 0;
	vector<long long> a(N + 1), b(N + 1);
	for (int i = 1; i <= N; i++) cin >> a[i];
	for (int i = 1; i <= N; i++) cin >> b[i];
	vector<long long> P(N + 1, 0);
	for (int i = 1; i <= N; i++) P[i] = P[i - 1] + (a[i] - b[i]);

	int Q;
	cin >> Q;
	vector<pair<int, int>> queries(Q);
	for (int i = 0; i < Q; i++) cin >> queries[i].first >> queries[i].second;

	// compress prefix values
	vector<long long> vals = P;
	sort(vals.begin(), vals.end());
	vals.erase(unique(vals.begin(), vals.end()), vals.end());
	int V = (int)vals.size();
	vector<int> pid(N + 1);
	for (int i = 0; i <= N; i++) pid[i] = lower_bound(vals.begin(), vals.end(), P[i]) - vals.begin();
	vector<vector<int>> posList(V);
	for (int i = 0; i <= N; i++) posList[pid[i]].push_back(i);

	int M = N + 1; // prefix positions 0..N
	int B = max(1, (int)(M / sqrt((double)max(1, Q))));
	int nb = (M + B - 1) / B;
	vector<vector<long long>> F(nb, vector<long long>(nb, 0));
	vector<int> freq(V, 0);
	for (int i = 0; i < nb; i++) {
		fill(freq.begin(), freq.end(), 0);
		long long cur = 0;
		for (int p = i * B; p < M; p++) {
			cur += freq[pid[p]];
			freq[pid[p]]++;
			if ((p + 1) % B == 0 || p == M - 1) F[i][p / B] = cur;
		}
	}

	vector<int> edge;
	edge.reserve(2 * B + 2);
	string out;
	out.reserve(Q * 4);
	for (auto [L, R] : queries) {
		int l = L - 1, r = R;
		int bl = l / B, br = r / B;
		long long ans = 0;
		if (bl == br) {
			edge.clear();
			for (int p = l; p <= r; p++) edge.push_back(pid[p]);
			sort(edge.begin(), edge.end());
			for (size_t i = 0; i < edge.size();) {
				size_t j = i;
				while (j < edge.size() && edge[j] == edge[i]) j++;
				long long c = (long long)(j - i);
				ans += c * (c - 1) / 2;
				i = j;
			}
		} else {
			int midL = (bl + 1) * B;
			int midR = br * B - 1;
			if (bl + 1 <= br - 1) ans = F[bl + 1][br - 1];
			edge.clear();
			for (int p = l; p < midL; p++) edge.push_back(pid[p]);
			for (int p = midR + 1; p <= r; p++) edge.push_back(pid[p]);
			sort(edge.begin(), edge.end());
			for (size_t i = 0; i < edge.size();) {
				size_t j = i;
				while (j < edge.size() && edge[j] == edge[i]) j++;
				long long c = (long long)(j - i);
				ans += c * (c - 1) / 2;
				if (bl + 1 <= br - 1) {
					const vector<int> &pl = posList[edge[i]];
					long long mid = (upper_bound(pl.begin(), pl.end(), midR) - pl.begin())
					              - (lower_bound(pl.begin(), pl.end(), midL) - pl.begin());
					ans += c * mid;
				}
				i = j;
			}
		}
		out += to_string(ans);
		out += '\n';
	}
	cout << out;
	return 0;
}
