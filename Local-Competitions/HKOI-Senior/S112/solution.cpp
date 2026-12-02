// S112 Spectrum Identification
// For rotation r of the basic spectrum P, the full spectrum compares
// S[i] against P[(i + r) mod M]. Grouping positions by i mod M:
// matches(r) = sum_c cnt[c][P[(c + r) mod M]], where cnt[c][colour]
// counts positions i = c (mod M) of S with that colour. Maximise over
// r in O(M^2); answer = N - max matches.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string S, P;
	cin >> S;
	int M;
	cin >> M >> P;
	auto col = [&](char ch) { return ch == 'B' ? 0 : ch == 'W' ? 1 : 2; };
	vector<array<int, 3>> cnt(M);
	for (auto &a : cnt) a = {0, 0, 0};
	for (int i = 0; i < N; i++) cnt[i % M][col(S[i])]++;
	int best = 0;
	for (int r = 0; r < M; r++) {
		int matches = 0;
		for (int c = 0; c < M; c++) matches += cnt[c][col(P[(c + r) % M])];
		best = max(best, matches);
	}
	cout << (N - best) << "\n";
	return 0;
}
