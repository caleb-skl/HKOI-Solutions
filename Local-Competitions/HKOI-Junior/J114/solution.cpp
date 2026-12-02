// J114 Pyramid: the cost of a peak height P is the NUMBER of
// positions that differ from the pyramid (the sample decides
// this: peak 8 on the sample costs 3, not the L1 distance 6).
// Position i, at distance d_i from the centre, already matches
// the pyramid iff a_i = P - d_i, i.e. P = a_i + d_i. So count
// the frequencies of a_i + d_i over all positions, take the
// most frequent value P >= H - 1 (ties: the largest P), and the
// cost is (2H - 1) minus that frequency.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int H;
	if (!(cin >> H)) return 0;
	int n = 2 * H - 1;
	unordered_map<long long, int> freq;
	freq.reserve(2 * n);
	for (int i = 0; i < n; i++) {
		long long a;
		cin >> a;
		int d = abs(i - (H - 1));
		freq[a + d]++;
	}
	long long bestP = -1;
	int bestF = -1;
	for (auto& kv : freq) {
		long long P = kv.first;
		int f = kv.second;
		if (P < H - 1) continue;
		if (f > bestF || (f == bestF && P > bestP)) {
			bestF = f;
			bestP = P;
		}
	}
	cout << (n - bestF) << "\n" << bestP << "\n";
	return 0;
}
