// PL18E Error
// The sum after adding a subset is fixed regardless of
// order, so feasibility is a path problem over subsets:
// reachable[mask] iff some element can be added last
// with reachable[mask \ {i}] and sum(mask) in range.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> a(N);
	for (int i = 0; i < N; i++) cin >> a[i];
	const long long LIM = 99999999;
	int SZ = 1 << N;
	vector<long long> sum(SZ, 0);
	for (int mask = 1; mask < SZ; mask++) {
		int b = __builtin_ctz(mask);
		sum[mask] = sum[mask & (mask - 1)] + a[b];
	}
	vector<char> reach(SZ, 0);
	reach[0] = 1;
	for (int mask = 1; mask < SZ; mask++) {
		if (sum[mask] < 0 || sum[mask] > LIM) continue;
		for (int i = 0; i < N; i++) if (mask & (1 << i)) {
			if (reach[mask ^ (1 << i)]) { reach[mask] = 1; break; }
		}
	}
	cout << (reach[SZ - 1] ? "OK" : "Error") << "\n";
	return 0;
}
