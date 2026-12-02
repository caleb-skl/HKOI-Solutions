// PL18D Differentiation
// Parse the strict format (optional sign, optional
// coefficient digits, optional x with optional exponent
// digits), differentiate termwise, re-emit in the same
// format: coefficient 1/-1 omitted on x-terms, exponent
// omitted when 1, empty result is "0".
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	if (!(cin >> s)) return 0;
	struct Term { long long coef; int exp; };
	vector<Term> terms;
	size_t i = 0, m = s.size();
	while (i < m) {
		long long sign = 1;
		if (s[i] == '+') i++;
		else if (s[i] == '-') { sign = -1; i++; }
		long long coef = 0;
		bool hasCoef = false;
		while (i < m && isdigit((unsigned char)s[i])) { coef = coef * 10 + (s[i] - '0'); i++; hasCoef = true; }
		int exp = 0;
		if (i < m && s[i] == 'x') {
			i++;
			exp = 1;
			long long e = 0;
			bool hasExp = false;
			while (i < m && isdigit((unsigned char)s[i])) { e = e * 10 + (s[i] - '0'); i++; hasExp = true; }
			if (hasExp) exp = (int)e;
		}
		if (!hasCoef) coef = 1;
		terms.push_back({sign * coef, exp});
	}
	string out;
	for (auto& t : terms) {
		if (t.exp == 0) continue;
		long long nc = t.coef * t.exp;
		int ne = t.exp - 1;
		if (!out.empty() || nc < 0) out += (nc < 0 ? '-' : '+');
		long long mag = llabs(nc);
		if (!(mag == 1 && ne >= 1)) out += to_string(mag);
		if (ne >= 1) {
			out += 'x';
			if (ne > 1) out += to_string(ne);
		}
	}
	if (out.empty()) out = "0";
	cout << out << "\n";
	return 0;
}
