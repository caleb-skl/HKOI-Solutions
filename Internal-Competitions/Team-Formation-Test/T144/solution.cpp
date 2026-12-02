// T144 Lost Sequence (two-step task)
// Mode A sees the first half of a sequence a (length 2n, values in
// [0, 2^20)) and outputs a 01-string s. Mode B sees the second half
// and s, and must output the LIS length of the whole sequence.
// The sufficient statistic of the first half is its patience-sorting
// profile: t[l] = the minimum possible tail value of an increasing
// subsequence of length l+1 in the first half. Mode B re-seeds the
// piles with this profile and continues patience sorting over the
// second half; the final number of piles is the LIS of a.
// Mode A encodes the profile compactly: the profile length L, then
// the gaps t[0], t[1]-t[0], ... (each >= 1 after the first, which is
// >= 0) in Elias gamma code. Mode B decodes and simulates.
#include <bits/stdc++.h>
using namespace std;

static string gammaEncode(unsigned long long x) {
	// Elias gamma for x >= 1
	int bits = 63 - __builtin_clzll(x);
	string s(bits, '0');
	for (int i = bits; i >= 0; i--) s += ((x >> i) & 1) ? '1' : '0';
	return s;
}
struct BitReader {
	const string& s;
	size_t pos = 0;
	BitReader(const string& str): s(str) {}
	unsigned long long gamma() {
		int zeros = 0;
		while (pos < s.size() && s[pos] == '0') { zeros++; pos++; }
		pos++; // the leading 1
		unsigned long long v = 1;
		for (int i = 0; i < zeros; i++) {
			v = (v << 1) | (pos < s.size() && s[pos] == '1' ? 1 : 0);
			pos++;
		}
		return v;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	char mode;
	if (!(cin >> mode)) return 0;
	int n;
	cin >> n;
	if (mode == 'A') {
		vector<int> piles;
		for (int i = 0; i < n; i++) {
			int x; cin >> x;
			auto it = lower_bound(piles.begin(), piles.end(), x);
			if (it == piles.end()) piles.push_back(x); else *it = x;
		}
		string out;
		out += gammaEncode((unsigned long long)piles.size() + 1); // L+1 (>= 1)
		unsigned long long prev = 0;
		for (size_t i = 0; i < piles.size(); i++) {
			unsigned long long gap = (i == 0) ? (unsigned long long)piles[0] + 1 : (unsigned long long)(piles[i] - piles[i - 1]);
			out += gammaEncode(gap);
			prev = piles[i];
		}
		(void)prev;
		cout << out << "\n";
	} else { // mode B
		vector<int> second(n);
		for (int i = 0; i < n; i++) cin >> second[i];
		long long L;
		cin >> L;
		string s;
		cin >> s;
		BitReader br(s);
		unsigned long long cnt = br.gamma() - 1;
		vector<int> piles;
		unsigned long long cur = 0;
		for (unsigned long long i = 0; i < cnt; i++) {
			unsigned long long gap = br.gamma();
			cur = (i == 0) ? gap - 1 : cur + gap;
			piles.push_back((int)cur);
		}
		for (int x : second) {
			auto it = lower_bound(piles.begin(), piles.end(), x);
			if (it == piles.end()) piles.push_back(x); else *it = x;
		}
		cout << piles.size() << "\n";
	}
	return 0;
}
