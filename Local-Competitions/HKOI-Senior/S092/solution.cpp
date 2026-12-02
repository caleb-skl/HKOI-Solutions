// S092 Santa's Gifts
// A gift of size s fits cart j iff W_j >= s and the cart's remaining
// volume is >= s, i.e. iff cap_j = min(W_j, rem_j) >= s. A segment
// tree over cart labels storing the maximum cap finds the
// smallest-labelled suitable cart in O(log M) per gift; loading
// decreases rem_j and hence cap_j.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> S(N);
	for (int i = 0; i < N; i++) cin >> S[i];
	vector<long long> W(M), rem(M);
	for (int j = 0; j < M; j++) { cin >> W[j] >> rem[j]; }
	int SZ = 1;
	while (SZ < M) SZ *= 2;
	vector<long long> seg(2 * SZ, -1);
	auto cap = [&](int j) { return min(W[j], rem[j]); };
	for (int j = 0; j < M; j++) seg[SZ + j] = cap(j);
	for (int i = SZ - 1; i >= 1; i--) seg[i] = max(seg[2 * i], seg[2 * i + 1]);
	auto pointUpdate = [&](int j) {
		int p = SZ + j;
		seg[p] = cap(j);
		for (p >>= 1; p; p >>= 1) seg[p] = max(seg[2 * p], seg[2 * p + 1]);
	};
	// first index with cap >= s, or -1
	auto findFirst = [&](long long s) {
		if (seg[1] < s) return -1;
		int p = 1;
		while (p < SZ) {
			p = (seg[2 * p] >= s) ? 2 * p : 2 * p + 1;
		}
		int j = p - SZ;
		return j < M ? j : -1;
	};
	string out;
	out.reserve(N * 4);
	for (int i = 0; i < N; i++) {
		int j = findFirst(S[i]);
		if (j == -1) {
			out += "0\n";
		} else {
			rem[j] -= S[i];
			pointUpdate(j);
			out += to_string(j + 1) + "\n";
		}
	}
	cout << out;
	return 0;
}
