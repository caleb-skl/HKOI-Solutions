// J081 Simple Calculator: evaluate assignment statements
// VAR = VALUE | VALUE+VALUE | VALUE-VALUE, where a VALUE is a
// variable (one capital letter) or an integer literal that may
// carry a leading '-'. Print every assigned variable, in
// alphabetical order, with its final value.
#include <bits/stdc++.h>
using namespace std;

long long parseValue(const string& s, int& pos, const long long val[26]) {
	if (pos < (int)s.size() && s[pos] >= 'A' && s[pos] <= 'Z') {
		return val[s[pos++] - 'A'];
	}
	int sign = 1;
	if (pos < (int)s.size() && s[pos] == '-') { sign = -1; pos++; }
	long long v = 0;
	while (pos < (int)s.size() && isdigit((unsigned char)s[pos])) {
		v = v * 10 + (s[pos] - '0');
		pos++;
	}
	return sign * v;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long val[26] = {0};
	bool assigned[26] = {false};
	for (int i = 0; i < N; i++) {
		string st;
		cin >> st;
		int lhs = st[0] - 'A';
		int pos = 2; // skip "X="
		long long result = parseValue(st, pos, val);
		if (pos < (int)st.size()) {
			char op = st[pos++];
			long long rhs = parseValue(st, pos, val);
			result = (op == '+') ? result + rhs : result - rhs;
		}
		val[lhs] = result;
		assigned[lhs] = true;
	}
	for (int i = 0; i < 26; i++)
		if (assigned[i]) cout << char('A' + i) << '=' << val[i] << "\n";
	return 0;
}
