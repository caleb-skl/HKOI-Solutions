// J082 Joining Metal Chains: minimum number of rings to open
// (and close) to join all chains into one. Component accounting
// (a loose ring joins two chains, merging three components into
// one; a ring opened in place joins two chains directly) shows
// that for d fully dismantled chains of total length A, the cost
// is N - d - 1 when A <= N - d - 1 (the loose rings do all the
// joining, with direct joins filling the rest) and A otherwise
// (surplus rings are attached singly). Dismantling the d
// smallest chains minimises A, so with A_d the sum of the d
// smallest lengths the answer is
//   min over d of (A_d <= N - d - 1 ? N - d - 1 : A_d).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> a(N);
	for (int i = 0; i < N; i++) cin >> a[i];
	sort(a.begin(), a.end());
	long long ans = N - 1; // d = 0: join directly
	long long A = 0;
	for (int d = 1; d <= N - 1; d++) {
		A += a[d - 1];
		long long cand = (A <= N - d - 1) ? (N - d - 1) : A;
		ans = min(ans, cand);
	}
	cout << ans << "\n";
	return 0;
}
