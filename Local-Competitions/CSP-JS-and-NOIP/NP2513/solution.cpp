// NP2513 諧音替換 (replace)
// For each query (A, B): count (position, pair index) such
// that replacing the occurrence of s_i1 at that position of
// A by s_i2 gives exactly B. Pairs are stored in a hash map
// keyed by (hash(s_i1), hash(s_i2)) with multiplicities.
// If |A| != |B| the answer is 0. Otherwise let L, R be the
// first and last positions where A and B differ: a valid
// window must cover [L, R], so for window length len the
// start ranges over [R-len+1, L] (len - (R-L) starts).
// Enumerate the distinct pair lengths and check each
// candidate window with O(1) rolling hashes (two mod primes).
#include <bits/stdc++.h>
using namespace std;
const int MOD1 = 1000000007, MOD2 = 1000000009, BASE = 9113823;
struct Key {
	uint64_t a, b;
	bool operator==(const Key &o) const { return a == o.a && b == o.b; }
};
struct KeyHash {
	size_t operator()(Key const &k) const noexcept {
		uint64_t x = k.a + 0x9e3779b97f4a7c15ULL;
		x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
		x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
		x = x ^ (x >> 31);
		uint64_t y = k.b + 0x9e3779b97f4a7c15ULL;
		y = (y ^ (y >> 30)) * 0xbf58476d1ce4e5b9ULL;
		y = (y ^ (y >> 27)) * 0x94d049bb133111ebULL;
		y = y ^ (y >> 31);
		return size_t(x * 1000000009ULL ^ y);
	}
};
int main() {
	if (!freopen("replace.in", "r", stdin)) return 0;
	if (!freopen("replace.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, q;
	if (!(cin >> n >> q)) return 0;
	vector<pair<string, string>> pairs(n);
	size_t maxLen = 0;
	for (int i = 0; i < n; i++) {
		cin >> pairs[i].first >> pairs[i].second;
		maxLen = max(maxLen, pairs[i].first.size());
	}
	vector<pair<string, string>> queries(q);
	for (int i = 0; i < q; i++) {
		cin >> queries[i].first >> queries[i].second;
		maxLen = max(maxLen, queries[i].first.size());
	}
	vector<int> pw1(maxLen + 1), pw2(maxLen + 1);
	pw1[0] = pw2[0] = 1;
	for (size_t i = 1; i <= maxLen; i++) {
		pw1[i] = (int)((long long)pw1[i - 1] * BASE % MOD1);
		pw2[i] = (int)((long long)pw2[i - 1] * BASE % MOD2);
	}
	auto strHash = [&](const string &s, const vector<int> &pw, int mod) {
		vector<int> h(s.size() + 1, 0);
		for (size_t i = 0; i < s.size(); i++) h[i + 1] = (int)(((long long)h[i] * BASE + (s[i] - 'a' + 1)) % mod);
		return h;
	};
	auto subHash = [&](const vector<int> &h, const vector<int> &pw, int mod, int pos, int len) {
		long long v = h[pos + len] - (long long)h[pos] * pw[len] % mod;
		if (v < 0) v += mod;
		return (int)v;
	};
	unordered_map<Key, int, KeyHash> dict;
	dict.reserve(n * 2);
	vector<int> lens;
	{
		vector<char> seen(maxLen + 1, 0);
		for (auto &pr : pairs) {
			auto h1a = strHash(pr.first, pw1, MOD1), h1b = strHash(pr.second, pw1, MOD1);
			auto h2a = strHash(pr.first, pw2, MOD2), h2b = strHash(pr.second, pw2, MOD2);
			int L = (int)pr.first.size();
			Key key{((uint64_t)(uint32_t)h1a[L] << 32) | (uint32_t)h1b[L],
			        ((uint64_t)(uint32_t)h2a[L] << 32) | (uint32_t)h2b[L]};
			dict[key]++;
			if (!seen[L]) { seen[L] = 1; lens.push_back(L); }
		}
	}
	sort(lens.begin(), lens.end());
	for (auto &qr : queries) {
		const string &A = qr.first, &B = qr.second;
		long long ans = 0;
		if (A.size() == B.size()) {
			int N = (int)A.size();
			int L = 0;
			while (L < N && A[L] == B[L]) L++;
			int R = N - 1;
			while (R >= 0 && A[R] == B[R]) R--;
			int D = R - L + 1;
			auto hA1 = strHash(A, pw1, MOD1), hB1 = strHash(B, pw1, MOD1);
			auto hA2 = strHash(A, pw2, MOD2), hB2 = strHash(B, pw2, MOD2);
			for (int len : lens) {
				if (len < D || len > N) continue;
				int pLo = R - len + 1, pHi = L;
				if (pLo < 0) pLo = 0;
				if (pHi > N - len) pHi = N - len;
				for (int p = pLo; p <= pHi; p++) {
					Key key{((uint64_t)(uint32_t)subHash(hA1, pw1, MOD1, p, len) << 32) | (uint32_t)subHash(hB1, pw1, MOD1, p, len),
					        ((uint64_t)(uint32_t)subHash(hA2, pw2, MOD2, p, len) << 32) | (uint32_t)subHash(hB2, pw2, MOD2, p, len)};
					auto it = dict.find(key);
					if (it != dict.end()) ans += it->second;
				}
			}
		}
		cout << ans << "\n";
	}
	return 0;
}
