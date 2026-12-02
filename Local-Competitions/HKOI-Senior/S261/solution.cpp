// S261 Tribal Occupation: flag i owns the segment up to the
// next flag. Let len[i] be segment lengths and R0 the current
// Red total. Moving one Red flag: removing it loses len[j]
// when the previous flag is Blue (or j is first), and is free
// when the previous flag is Red (the segment stays Red).
// Inserting it gains P1 - 1 before the first flag, or
// len[i] - 1 inside a Blue segment i; after removing a flag
// whose predecessor is Blue, the merged Blue segment offers
// len[j-1] + len[j] - 1. Maximise over all choices.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long M;
	if (!(cin >> N >> M)) return 0;
	vector<char> C(N);
	vector<long long> P(N);
	for (int i = 0; i < N; i++) cin >> C[i] >> P[i];
	if (N == 1) { // sole Red flag: move it to cell 1, claim all
		cout << M << "\n";
		return 0;
	}
	vector<long long> len(N);
	for (int i = 0; i < N; i++) len[i] = (i + 1 < N ? P[i + 1] : M + 1) - P[i];
	long long R0 = 0;
	for (int i = 0; i < N; i++) if (C[i] == 'R') R0 += len[i];
	long long G = max(P[0] - 1, 0LL); // best insertion gain, original layout
	for (int i = 0; i < N; i++) if (C[i] == 'B') G = max(G, len[i] - 1);
	long long ans = R0; // move nothing
	for (int j = 0; j < N; j++) {
		if (C[j] != 'R') continue;
		long long tot;
		if (j == 0) {
			tot = R0 - len[0] + max(G, P[1] - 1);
		} else if (C[j - 1] == 'R') {
			tot = R0 + G;
		} else {
			tot = R0 - len[j] + max(G, len[j - 1] + len[j] - 1);
		}
		ans = max(ans, tot);
	}
	cout << ans << "\n";
	return 0;
}
