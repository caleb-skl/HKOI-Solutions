// T101 Peanuts II
// F friends can be satisfied iff sum_i min(P_i, F) >= N * F: kind i can
// give at most one peanut to each friend and has P_i peanuts, so it can
// serve at most min(P_i, F) friends; by Gale's theorem for complete
// bipartite b-matching this total-slots condition is also sufficient.
// Feasibility is monotone in F, so binary search the maximum.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int P;
	long long N;
	if (!(cin >> P >> N)) return 0;
	vector<long long> cnt(P);
	long long total = 0;
	for (int i = 0; i < P; i++) { cin >> cnt[i]; total += cnt[i]; }
	auto feasible = [&](long long F) -> bool {
		__int128 slots = 0;
		for (long long c : cnt) {
			slots += min(c, F);
			if (slots >= (__int128)N * F) return true;
		}
		return slots >= (__int128)N * F;
	};
	long long lo = 0, hi = total / N + 1; // lo feasible, hi infeasible
	while (hi - lo > 1) {
		long long mid = lo + (hi - lo) / 2;
		if (feasible(mid)) lo = mid; else hi = mid;
	}
	cout << lo << "\n";
	return 0;
}
