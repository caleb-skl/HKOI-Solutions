// S081 Black Day
// A month's 13th day is a Black Day iff its absolute day number is
// congruent modulo W to the reference date's. Absolute day of
// (Y, m, d) = daysBeforeYear(Y) + monthPrefix[m] + (d - 1), with
// daysBeforeYear(Y) = (Y-1) * baseYear + floor((Y-1)/L) * D_Leap and
// month prefixes precomputed for leap and non-leap years. Months
// with fewer than 13 days have no 13th. Count Black Days for every
// year in [A, B] and report the maximum with all attaining years.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int M, W, L, MLeap, DLeap;
	if (!(cin >> M >> W >> L >> MLeap >> DLeap)) return 0;
	vector<ll> D(M + 1);
	ll baseYear = 0;
	for (int i = 1; i <= M; i++) { cin >> D[i]; baseYear += D[i]; }
	ll Yul; int Mul, Dul;
	cin >> Yul >> Mul >> Dul;
	ll A, B;
	cin >> A >> B;
	// month prefixes (days before month m) for non-leap and leap years
	vector<ll> preN(M + 2, 0), preL(M + 2, 0);
	for (int m = 1; m <= M; m++) {
		preN[m + 1] = preN[m] + D[m];
		preL[m + 1] = preL[m] + D[m] + (m == MLeap ? DLeap : 0);
	}
	auto daysBeforeYear = [&](ll Y) {
		return (Y - 1) * baseYear + ((Y - 1) / L) * (ll)DLeap;
	};
	auto absDay = [&](ll Y, int m, int d) {
		bool leap = (Y % L == 0);
		return daysBeforeYear(Y) + (leap ? preL[m] : preN[m]) + (d - 1);
	};
	ll refMod = ((absDay(Yul, Mul, Dul) % W) + W) % W;
	int best = -1;
	vector<ll> years;
	for (ll Y = A; Y <= B; Y++) {
		bool leap = (Y % L == 0);
		const vector<ll> &pre = leap ? preL : preN;
		ll start = daysBeforeYear(Y);
		int cnt = 0;
		for (int m = 1; m <= M; m++) {
			ll len = D[m] + (leap && m == MLeap ? DLeap : 0);
			if (len < 13) continue;
			ll day = start + pre[m] + 12;
			if (((day % W) + W) % W == refMod) cnt++;
		}
		if (cnt > best) { best = cnt; years = {Y}; }
		else if (cnt == best) years.push_back(Y);
	}
	cout << best << "\n";
	for (size_t i = 0; i < years.size(); i++) {
		if (i) cout << ' ';
		cout << years[i];
	}
	cout << "\n";
	return 0;
}
