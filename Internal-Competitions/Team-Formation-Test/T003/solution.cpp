// T003 Scheduling Lectures: partition the ordered topics into the
// fewest lectures (each totalling at most L), breaking ties by the
// minimum total dissatisfaction index.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	long long L, C;
	if (!(cin >> n >> L >> C)) return 0;
	vector<long long> t(n + 1), pref(n + 1, 0);
	for (int i = 1; i <= n; i++) { cin >> t[i]; pref[i] = pref[i - 1] + t[i]; }
	auto DI = [&](long long freeT) -> long long {
		if (freeT == 0) return 0;
		if (freeT <= 10) return -C;
		return (freeT - 10) * (freeT - 10);
	};
	const long long INF = (long long)4e18;
	vector<long long> lec(n + 1, INF), di(n + 1, INF);
	lec[0] = 0; di[0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j < i; j++) {
			long long sum = pref[i] - pref[j];
			if (sum > L || lec[j] == INF) continue;
			long long nl = lec[j] + 1, nd = di[j] + DI(L - sum);
			if (nl < lec[i] || (nl == lec[i] && nd < di[i])) {
				lec[i] = nl; di[i] = nd;
			}
		}
	}
	cout << lec[n] << ' ' << di[n] << "\n";
	return 0;
}
