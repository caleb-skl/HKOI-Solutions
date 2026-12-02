// T092 The Golden Axe
// Throwing axe h (< N) either produces one axe of a chosen higher kind
// (targeted) or one of EVERY higher kind (blanket). Writing y_h for the
// number of blanket throws of kind h and x_h for the targeted ones, the
// balance equations show the number bought is forced:
//   buys = sum(A) - 1 - sum_h y_h * (N - 1 - h),
// so minimising buys means maximising W = sum_h y_h * (N-1-h).
// Feasibility of the targeted allocation reduces, per kind j, to
// x_j <= U_j and x_j >= L_j with U_j - L_j governed by the bound
//   y_h <= B_h := V_h + [h == 1] - A_h,
//   V_h = sum_{l < h} ([l == 1] + Y_l - A_l),  Y_l = sum_{m < l} y_m.
// Larger earlier y_h only relaxes later bounds, so the greedy takes
// y_h as large as possible: y_h = min(B_h, remaining budget / (N-1-h)),
// where the budget is sum(A) - 1 (from buys >= 0). B_h < 0 means the
// collection is impossible.
#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;
string toString(i128 x) {
	if (x == 0) return "0";
	bool neg = x < 0;
	if (neg) x = -x;
	string s;
	while (x > 0) { s.push_back('0' + (int)(x % 10)); x /= 10; }
	if (neg) s.push_back('-');
	reverse(s.begin(), s.end());
	return s;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> A(N + 1);
	i128 sumA = 0;
	for (int i = 1; i <= N; i++) { long long v; cin >> v; A[i] = v; sumA += v; }
	if (N == 1) {
		if (A[1] == 0) { cout << -1 << "\n"; return 0; }
		cout << toString((i128)A[1] - 1) << "\n";
		return 0;
	}
	i128 budget = sumA - 1;
	i128 W = 0, Y = 0, V = 0;
	for (int h = 1; h <= N - 1; h++) {
		i128 delta = (h == 1) ? 1 : 0;
		i128 B = V + delta - (i128)A[h];
		if (B < 0) { cout << -1 << "\n"; return 0; }
		long long w = (long long)(N - 1 - h);
		i128 y;
		if (w > 0) {
			y = (budget - W) / (i128)w;
			if (y > B) y = B;
		} else {
			y = B;
		}
		if (y < 0) y = 0;
		W += y * (i128)w;
		V = V + delta + Y - (i128)A[h];
		Y += y;
	}
	i128 buys = sumA - 1 - W;
	if (buys < 0) { cout << -1 << "\n"; return 0; }
	cout << toString(buys) << "\n";
	return 0;
}
