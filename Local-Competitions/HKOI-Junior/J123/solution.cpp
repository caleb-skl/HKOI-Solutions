// J123 Cheating Dice: find the cheapest guess (c, v) worth more
// than the last guess, where worth = 6c + v and a guess is valid
// iff at least c of the dice show 1 or v (only 1s when v = 1;
// 1s are wild). Every worth W corresponds to exactly one
// (c, v) with v in 1..6, so scan W upward from 6C + V + 1.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long C, V;
	if (!(cin >> N >> C >> V)) return 0;
	long long cnt[7] = {0};
	for (int i = 0; i < 5 * N; i++) {
		int d;
		cin >> d;
		cnt[d]++;
	}
	auto avail = [&](long long v) -> long long {
		if (v == 1) return cnt[1];
		return cnt[1] + cnt[v];
	};
	for (long long W = 6 * C + V + 1;; W++) {
		long long v = (W - 1) % 6 + 1;
		long long c = (W - v) / 6;
		if (c >= 1 && avail(v) >= c) {
			cout << c << ' ' << v << "\n";
			return 0;
		}
	}
}
