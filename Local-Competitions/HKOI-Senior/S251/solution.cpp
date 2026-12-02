// S251 Path of Fortune
// Decisions are independent once the forced ones are removed: a static
// assignment of colours/payments is feasible iff the total reds used <= R
// and total blues used <= B (consumption is monotone, and before any (R,B)
// decision the total used is at most (final total) - 1 <= R + B - 1, so some
// colour is still available). Hence: pay the cheapest x's on each side.
// Paying px of the (R,T) options costs the sum of the px smallest x (prefix
// sums of the sorted list); the marginal costs are nondecreasing, so after
// the forced payments px0, py0 the extra payments needed to also fit the
// (R,B) decisions are the cheapest remaining marginals from both sides.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long R, B;
	if (!(cin >> R >> B)) return 0;
	int Q;
	cin >> Q;
	long long rr = 0, bb = 0, nRB = 0, forced = 0;
	vector<long long> X, Y;
	auto parse = [](const string& s, long long& x) -> int {
		if (s == "R") return 0;
		if (s == "B") return 1;
		x = stoll(s.substr(2)); // "T-x"
		return 2;
	};
	for (int i = 0; i < Q; i++) {
		string s1, s2;
		cin >> s1 >> s2;
		long long x1 = 0, x2 = 0;
		int t1 = parse(s1, x1), t2 = parse(s2, x2);
		if (t1 == 0 && t2 == 0) rr++;
		else if (t1 == 1 && t2 == 1) bb++;
		else if (t1 == 2 && t2 == 2) forced += min(x1, x2);
		else if ((t1 == 0 && t2 == 1) || (t1 == 1 && t2 == 0)) nRB++;
		else if (t1 == 2 || t2 == 2) {
			long long x = (t1 == 2 ? x1 : x2);
			int other = (t1 == 2 ? t2 : t1);
			if (other == 0) X.push_back(x);
			else Y.push_back(x);
		}
	}
	if (rr > R || bb > B) {
		cout << -1 << "\n";
		return 0;
	}
	long long Rp = R - rr, Bp = B - bb;
	sort(X.begin(), X.end());
	sort(Y.begin(), Y.end());
	vector<long long> preX(X.size() + 1, 0), preY(Y.size() + 1, 0);
	for (size_t i = 0; i < X.size(); i++) preX[i + 1] = preX[i] + X[i];
	for (size_t i = 0; i < Y.size(); i++) preY[i + 1] = preY[i] + Y[i];
	long long px0 = max(0LL, (long long)X.size() - Rp);
	long long py0 = max(0LL, (long long)Y.size() - Bp);
	long long T0 = (long long)X.size() + (long long)Y.size() + nRB - Rp - Bp;
	if (T0 > (long long)X.size() + (long long)Y.size()) {
		cout << -1 << "\n";
		return 0;
	}
	long long px = px0, py = py0;
	long long extra = max(0LL, T0 - px0 - py0);
	while (extra-- > 0) {
		long long mx = (px < (long long)X.size() ? X[px] : (long long)4e18);
		long long my = (py < (long long)Y.size() ? Y[py] : (long long)4e18);
		if (mx <= my) px++;
		else py++;
	}
	cout << forced + preX[px] + preY[py] << "\n";
	return 0;
}
