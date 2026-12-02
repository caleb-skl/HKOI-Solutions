// NP2103 - Network Connection (network)
// An address is valid iff it has the form a.b.c.d:e with
// 0 <= a,b,c,d <= 255, 0 <= e <= 65535 and no component
// carrying a redundant leading zero. Servers register
// their address (first one wins); clients look it up.
#include <bits/stdc++.h>
using namespace std;

bool parseNum(const string& s, int limit) {
	if (s.empty()) return false;
	if (s.size() > 1 && s[0] == '0') return false; // leading zero
	long long v = 0;
	for (char ch : s) {
		if (ch < '0' || ch > '9') return false;
		v = v * 10 + (ch - '0');
		if (v > limit) return false;
	}
	return true;
}

bool validAddress(const string& ad) {
	// exactly one ':'
	size_t colon = ad.find(':');
	if (colon == string::npos) return false;
	if (ad.find(':', colon + 1) != string::npos) return false;
	string ip = ad.substr(0, colon);
	string port = ad.substr(colon + 1);
	if (!parseNum(port, 65535)) return false;
	// ip: exactly three '.', four components
	int parts = 0;
	size_t start = 0;
	while (true) {
		size_t dot = ip.find('.', start);
		string tok = (dot == string::npos) ? ip.substr(start) : ip.substr(start, dot - start);
		if (!parseNum(tok, 255)) return false;
		parts++;
		if (dot == string::npos) break;
		start = dot + 1;
	}
	return parts == 4;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("network.in", "r", stdin)) return 0;
	freopen("network.out", "w", stdout);
	int n;
	if (!(cin >> n)) return 0;
	unordered_map<string, int> serverAt;
	for (int i = 1; i <= n; i++) {
		string op, ad;
		cin >> op >> ad;
		if (!validAddress(ad)) {
			cout << "ERR\n";
		} else if (op == "Server") {
			if (serverAt.count(ad)) cout << "FAIL\n";
			else { serverAt[ad] = i; cout << "OK\n"; }
		} else { // Client
			auto it = serverAt.find(ad);
			if (it == serverAt.end()) cout << "FAIL\n";
			else cout << it->second << "\n";
		}
	}
	return 0;
}
