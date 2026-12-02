// T062 Tappy World: range add, print final heights (difference array).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> diff(N + 2, 0);
	for (int i = 0; i < M; i++) {
		int X, Y;
		long long D;
		cin >> X >> Y >> D;
		int lo = min(X, Y), hi = max(X, Y);
		diff[lo] += D;
		if (hi + 1 <= N) diff[hi + 1] -= D;
	}
	long long cur = 0;
	for (int i = 1; i <= N; i++) {
		cur += diff[i];
		cout << cur << '\n';
	}
	return 0;
}
