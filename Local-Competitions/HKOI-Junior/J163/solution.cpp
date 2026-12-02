// J163 Stone Game: every move changes one pile by exactly 1
// towards V, so the game lasts exactly sum |S_i - V| moves no
// matter how the players choose; Alice (first) wins iff that
// total is odd. Sort S with prefix sums; each query is answered
// with one binary search.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> S(N);
	for (int i = 0; i < N; i++) cin >> S[i];
	sort(S.begin(), S.end());
	vector<long long> pref(N + 1, 0);
	for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + S[i];
	int Q;
	cin >> Q;
	while (Q--) {
		long long V;
		cin >> V;
		long long k = lower_bound(S.begin(), S.end(), V) - S.begin();
		__int128 tot = (__int128)V * k - pref[k] + (pref[N] - pref[k]) - (__int128)V * (N - k);
		cout << (tot % 2 == 1 ? "Alice\n" : "Robo\n");
	}
	return 0;
}
