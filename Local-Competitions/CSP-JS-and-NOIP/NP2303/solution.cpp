// NP2303 一元二次方程 (uqe)
// Larger root of ax^2 + bx + c = 0. With D = b^2 - 4ac
// and sqrt(D) = u*sqrt(t) (t squarefree), the larger
// root is (-b + sign(a)*u*sqrt(t)) / (2a). If t == 1
// the root is rational and printed as one reduced
// fraction; otherwise print p/q + surd where the surd
// term's coefficient is always >= 0 after normalising
// denominators positive.
#include <bits/stdc++.h>
using namespace std;
long long llgcd(long long a, long long b) {
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b) { long long t = a % b; a = b; b = t; }
	return a;
}
string fracStr(long long num, long long den) { // den > 0, reduced by caller
	if (den == 1) return to_string(num);
	return to_string(num) + "/" + to_string(den);
}
int main() {
	if (!freopen("uqe.in", "r", stdin)) return 0;
	if (!freopen("uqe.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int M;
	long long T;
	if (!(cin >> M >> T)) return 0;
	for (int i = 0; i < M; i++) {
		long long a, b, c;
		cin >> a >> b >> c;
		long long D = b * b - 4 * a * c;
		if (D < 0) { cout << "NO\n"; continue; }
		long long u = 1, t = D;
		if (D == 0) { u = 0; t = 1; }
		for (long long p = 2; p * p <= t; p++) {
			while (t % (p * p) == 0) { t /= p * p; u *= p; }
		}
		long long sigma = (a > 0) ? 1 : -1;
		if (t == 1) {
			long long num = -b + sigma * u, den = 2 * a;
			if (den < 0) { num = -num; den = -den; }
			long long g = llgcd(num, den);
			cout << fracStr(num / g, den / g) << "\n";
			continue;
		}
		// rational part -b / (2a)
		long long n1 = -b, d1 = 2 * a;
		if (d1 < 0) { n1 = -n1; d1 = -d1; }
		long long g1 = llgcd(n1, d1);
		long long p = n1 / g1, q = d1 / g1;
		// surd coefficient sigma*u / (2a), normalised >= 0
		long long n2 = sigma * u, d2 = 2 * a;
		if (d2 < 0) { n2 = -n2; d2 = -d2; }
		long long g2 = llgcd(n2, d2);
		long long r = n2 / g2, s = d2 / g2;
		string surd;
		if (r == 1 && s == 1) surd = "sqrt(" + to_string(t) + ")";
		else if (r == 1) surd = "sqrt(" + to_string(t) + ")/" + to_string(s);
		else if (s == 1) surd = to_string(r) + "*sqrt(" + to_string(t) + ")";
		else surd = to_string(r) + "*sqrt(" + to_string(t) + ")/" + to_string(s);
		if (p == 0) cout << surd << "\n";
		else cout << fracStr(p, q) << "+" << surd << "\n";
	}
	return 0;
}
