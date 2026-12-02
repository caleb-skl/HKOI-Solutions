// NP2012 - Zoo
// The bought feeds are exactly the q_i of rules whose bit
// p_i is set in at least one kept animal. A bit position is
// "dangerous" if some rule on it names a feed that is not
// bought. An animal can be added iff it has no dangerous
// bit set, so with D dangerous bits among the k positions,
// 2^(k - D) animals are addable in total; all n kept
// animals are among them, giving 2^(k - D) - n.
#include <bits/stdc++.h>
using namespace std;

static string toString(unsigned __int128 v) {
	if (v == 0) return "0";
	string s;
	while (v > 0) {
		s.push_back('0' + (int)(v % 10));
		v /= 10;
	}
	reverse(s.begin(), s.end());
	return s;
}

int main() {
	if (!freopen("zoo.in", "r", stdin)) return 0;
	if (!freopen("zoo.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k, m;
	long long c;
	if (!(cin >> n >> k >> m >> c)) return 0;
	unsigned long long bitOr = 0;
	for (int i = 0; i < n; i++) {
		unsigned long long a;
		cin >> a;
		bitOr |= a;
	}
	vector<int> ps(m);
	vector<int> qs(m);
	vector<int> bought;
	bought.reserve(m);
	for (int i = 0; i < m; i++) {
		cin >> ps[i] >> qs[i];
		if (ps[i] < 64 && ((bitOr >> ps[i]) & 1ULL)) bought.push_back(qs[i]);
	}
	sort(bought.begin(), bought.end());
	bought.erase(unique(bought.begin(), bought.end()), bought.end());
	long long dangerous = 0;
	bool seenBit[64] = {};
	for (int i = 0; i < m; i++) {
		int p = ps[i];
		if (p < 0 || p >= k || seenBit[p]) continue;
		if (!binary_search(bought.begin(), bought.end(), qs[i])) {
			seenBit[p] = true;
			dangerous++;
		}
	}
	unsigned __int128 total = (unsigned __int128)1 << (k - dangerous);
	unsigned __int128 ans = total - (unsigned __int128)(unsigned long long)n;
	cout << toString(ans) << '\n';
	return 0;
}
