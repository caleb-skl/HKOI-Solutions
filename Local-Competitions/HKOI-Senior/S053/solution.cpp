// S053 Atlantis
// Split the 2N heights into N pairs differing by the same K > 0;
// controllers are the lower elements of the pairs. The smallest
// height must be a controller, so K = h_i - h_min for some i.
// For a fixed K the pairing is forced greedily (the smallest
// remaining height is a controller and its island must be exactly
// K above it), which decides feasibility in O(N log N). Candidate
// K values are also filtered by the sum condition
// sum = 2 * (sum of controllers) + N * K.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> h(2 * N);
	long long total = 0;
	for (auto &x : h) { cin >> x; total += x; }
	sort(h.begin(), h.end());
	int mn = h[0];
	// candidate K values: distinct positive differences from mn
	vector<int> cand;
	for (int i = 1; i < 2 * N; i++) {
		int K = h[i] - mn;
		if (K > 0 && (cand.empty() || cand.back() != K)) cand.push_back(K);
	}
	for (int K : cand) {
		// sum filter: total - N*K must be even and nonnegative
		long long rest = total - (long long)N * K;
		if (rest < 0 || (rest & 1LL)) continue;
		map<int, int> cnt;
		for (int x : h) cnt[x]++;
		vector<int> controllers;
		controllers.reserve(N);
		bool ok = true;
		while (!cnt.empty() && ok) {
			auto it = cnt.begin();
			int v = it->first;
			if (--(it->second) == 0) cnt.erase(it);
			auto jt = cnt.find(v + K);
			if (jt == cnt.end()) { ok = false; break; }
			if (--(jt->second) == 0) cnt.erase(jt);
			controllers.push_back(v);
		}
		if (ok && (int)controllers.size() == N) {
			cout << K << "\n";
			for (int c : controllers) cout << c << "\n";
			return 0;
		}
	}
	return 0; // a solution is guaranteed by the statement
}
