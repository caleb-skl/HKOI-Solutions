// PL21J - Just Skip It
// Each attempt shows no ad (probability p0 > 0) or an ad
// of length 5, 15, 20 or 6 seconds. Refreshing costs
// 1 second and redraws. In an optimal strategy an ad is
// watched iff its length is at most 1 + E (E = optimal
// expected remaining time), so the optimal policy is a
// threshold policy. For a threshold tau (watch ads with
// length <= tau), E(tau) = (sum_{t <= tau} p_t * t +
// P(t > tau)) / P(t <= tau or no ad), and the answer is
// the minimum over tau in {0, 5, 6, 15, 20}.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long p0, p5, p15, p20, p6;
	if (!(cin >> p0 >> p5 >> p15 >> p20 >> p6)) return 0;
	vector<pair<long long, long long>> ads = {{5, p5}, {15, p15}, {20, p20}, {6, p6}};
	double best = 1e100;
	for (long long tau : {0LL, 5LL, 6LL, 15LL, 20LL}) {
		long long accP = p0, rejP = 0;
		double accT = 0;
		for (auto [t, p] : ads) {
			if (t <= tau) { accP += p; accT += (double)p * (double)t; }
			else rejP += p;
		}
		double E = (accT + (double)rejP) / (double)accP;
		best = min(best, E);
	}
	cout.setf(ios::fixed);
	cout << setprecision(10) << best << "\n";
	return 0;
}
