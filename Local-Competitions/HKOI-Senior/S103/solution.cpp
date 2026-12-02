// S103 Flexibility
// Balance: W + (left masses) = (right masses), each mass used at
// most once, i.e. sum eps_i A_i = W with eps_i in {-1, 0, +1}
// (+1 = right, -1 = left). Since A_{i+1} >= 3 A_i, the sum of all
// smaller masses is < A_i / 2, so at each mass (largest first) the
// coefficient is forced: if the remaining target exceeds what the
// smaller masses can adjust, this mass must be used on the
// appropriate side; if it is within their range, it must be skipped.
// 128-bit arithmetic (A_i up to 2^60, N up to 35).
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
static bool readI128(i128 &out) {
	string s;
	if (!(cin >> s)) return false;
	size_t i = 0;
	bool neg = false;
	if (i < s.size() && (s[i] == '-' || s[i] == '+')) { neg = s[i] == '-'; i++; }
	i128 v = 0;
	for (; i < s.size(); i++) v = v * 10 + (s[i] - '0');
	out = neg ? -v : v;
	return true;
}
static string toString(i128 v) {
	if (v == 0) return "0";
	bool neg = v < 0;
	if (neg) v = -v;
	string s;
	while (v > 0) { s.push_back('0' + (int)(v % 10)); v /= 10; }
	if (neg) s.push_back('-');
	reverse(s.begin(), s.end());
	return s;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i128 W;
	long long N;
	if (!readI128(W)) return 0;
	if (!(cin >> N)) return 0;
	vector<i128> A(N);
	for (int i = 0; i < N; i++) { long long x; cin >> x; A[i] = x; }
	vector<i128> pref(N + 1, 0); // pref[i] = sum of A[0..i-1]
	for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + A[i];
	vector<int> eps(N, 0);
	i128 R = W;
	for (int i = N - 1; i >= 0; i--) {
		i128 smaller = pref[i];
		if (R > smaller) { eps[i] = 1; R -= A[i]; }
		else if (R < -smaller) { eps[i] = -1; R += A[i]; }
		else eps[i] = 0;
	}
	if (R != 0) { cout << "Impossible\n"; return 0; }
	vector<i128> left, right;
	for (int i = 0; i < N; i++) {
		if (eps[i] == -1) left.push_back(A[i]);
		else if (eps[i] == 1) right.push_back(A[i]);
	}
	cout << left.size();
	for (auto &v : left) cout << ' ' << toString(v);
	cout << "\n" << right.size();
	for (auto &v : right) cout << ' ' << toString(v);
	cout << "\n";
	return 0;
}
