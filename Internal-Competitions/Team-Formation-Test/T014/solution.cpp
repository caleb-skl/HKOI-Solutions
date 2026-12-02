// T014 Decoder of convolutional codes: Viterbi decoding. The encoder
// has state (M_{j-2}, M_{j-1}) and, for input bit M_j, emits
// X'_j = M_{j-2} ^ M_{j-1} ^ M_j then X''_j = M_{j-2} ^ M_j.
// Find an input stream whose encoding is closest (Hamming) to the
// received stream; output the distance and one such stream.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string recv;
	cin >> recv;
	int S = N / 2; // number of input bits
	const int INF = 1e9;
	vector<array<int, 4>> dp(S + 1);
	vector<array<int, 4>> preState(S + 1), preBit(S + 1);
	for (int s = 0; s < 4; s++) dp[0][s] = INF;
	dp[0][0] = 0; // initial state (M_{j-2}, M_{j-1}) = (0, 0)
	for (int j = 0; j < S; j++) {
		for (int s = 0; s < 4; s++) dp[j + 1][s] = INF;
		int r0 = recv[2 * j] - '0', r1 = recv[2 * j + 1] - '0';
		for (int s = 0; s < 4; s++) if (dp[j][s] < INF) {
			int m2 = (s >> 1) & 1, m1 = s & 1; // state = (M_{j-2}, M_{j-1})
			for (int bit = 0; bit <= 1; bit++) {
				int xp = m2 ^ m1 ^ bit;
				int xs = m2 ^ bit;
				int cost = dp[j][s] + (xp != r0) + (xs != r1);
				int ns = (m1 << 1) | bit; // new state (M_{j-1}, M_j)
				if (cost < dp[j + 1][ns]) {
					dp[j + 1][ns] = cost;
					preState[j + 1][ns] = s;
					preBit[j + 1][ns] = bit;
				}
			}
		}
	}
	int best = 0;
	for (int s = 1; s < 4; s++) if (dp[S][s] < dp[S][best]) best = s;
	cout << dp[S][best] << "\n";
	string out(S, '0');
	int cur = best;
	for (int j = S; j >= 1; j--) {
		out[j - 1] = char('0' + preBit[j][cur]);
		cur = preState[j][cur];
	}
	cout << out << "\n";
	return 0;
}
