// J224 Digit Implant Strategy: insert digit x into the decimal
// string T (lengths up to 10^6) minimising |S - T'|. All results
// have length |T| + 1. If that is longer than |S| the smallest
// insertion wins; if shorter, the largest. If |S| = |T| + 1, find
// the largest insertion result <= S and the smallest >= S: insertion
// results are compared with S and with each other by longest-common-
// prefix queries answered with double-mod rolling hashes of the
// virtual inserted strings, then the two candidate differences are
// compared by string subtraction.
#include <bits/stdc++.h>
using namespace std;
struct Hasher {
	int mod;
	long long base;
	vector<int> pw, h; // for one fixed string
	Hasher() {}
	Hasher(const string& s, int mod_, long long base_) : mod(mod_), base(base_) {
		int n = (int)s.size();
		pw.assign(n + 1, 0);
		h.assign(n + 1, 0);
		pw[0] = 1;
		for (int i = 0; i < n; i++) {
			pw[i + 1] = (int)(pw[i] * base % mod);
			h[i + 1] = (int)((h[i] * base + (s[i] - '0' + 1)) % mod);
		}
	}
	// hash of s[l, r)
	int get(int l, int r) const {
		long long v = h[r] - (long long)h[l] * pw[r - l] % mod;
		if (v < 0) v += mod;
		return (int)v;
	}
};
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string S, T, xs;
	if (!(cin >> S)) return 0;
	cin >> T >> xs;
	char xc = xs[0];
	int n = (int)S.size(), m = (int)T.size();
	int L = m + 1;
	auto build = [&](int pos) { // T with xc inserted before position pos
		return T.substr(0, pos) + string(1, xc) + T.substr(pos);
	};
	if (L > n) { // every T' > S: smallest T'
		int pos = m;
		for (int i = 0; i < m; i++) if (T[i] > xc) { pos = i; break; }
		cout << build(pos) << "\n";
		return 0;
	}
	if (L < n) { // every T' < S: largest T'
		int pos = m;
		for (int i = 0; i < m; i++) if (T[i] < xc) { pos = i; break; }
		cout << build(pos) << "\n";
		return 0;
	}
	// L == n: hash structures for T and S (two mods)
	const int MOD1 = 1000000007, MOD2 = 1000000009;
	const long long BASE = 9113823LL % MOD1;
	Hasher t1(T, MOD1, 9113823LL), t2(T, MOD2, 97266353LL % MOD2);
	Hasher s1(S, MOD1, 9113823LL), s2(S, MOD2, 97266353LL % MOD2);
	vector<int> pwT1(max(n, m) + 2), pwT2(max(n, m) + 2);
	// powers for the virtual strings use the T hashers' power tables;
	// a virtual substring hash is assembled from <= 3 pieces.
	auto pieceHash = [&](const Hasher& ht, const Hasher& hs, int pos, int l, int r, int mod) -> int {
		// hash of T'(pos)[l, r): T'(pos) = T[0..pos) + xc + T[pos..m)
		long long val = 0;
		int len = 0;
		auto add = [&](int pieceHashVal, int pieceLen) {
			val = (val * ht.pw[pieceLen] + pieceHashVal) % mod;
			len += pieceLen;
		};
		// part inside T[0..pos)
		int a1 = max(l, 0), b1 = min(r, pos);
		if (a1 < b1) add(ht.get(a1, b1), b1 - a1);
		// the inserted digit at index pos
		if (l <= pos && pos < r) add(xc - '0' + 1, 1);
		// part inside T[pos..m): virtual index k maps to T index k - 1
		int a2 = max(l, pos + 1), b2 = min(r, L);
		if (a2 < b2) add(ht.get(a2 - 1, b2 - 1), b2 - a2);
		(void)hs;
		return (int)val;
	};
	auto vhash = [&](int pos, int l, int r) -> pair<int, int> {
		return {pieceHash(t1, s1, pos, l, r, MOD1), pieceHash(t2, s2, pos, l, r, MOD2)};
	};
	auto lcpVS = [&](int pos) { // LCP of T'(pos) and S
		int lo = 0, hi = L;
		while (lo < hi) {
			int mid = (lo + hi + 1) / 2;
			auto vh = vhash(pos, 0, mid);
			if (vh.first == s1.get(0, mid) && vh.second == s2.get(0, mid)) lo = mid;
			else hi = mid - 1;
		}
		return lo;
	};
	auto charAt = [&](int pos, int k) -> char {
		if (k < pos) return T[k];
		if (k == pos) return xc;
		return T[k - 1];
	};
	auto cmpVS = [&](int pos) { // -1 if T'(pos) < S, 0 if equal, 1 if >
		int k = lcpVS(pos);
		if (k >= L) return 0;
		char a = charAt(pos, k), b = S[k];
		return a < b ? -1 : 1;
	};
	auto lcpVV = [&](int p, int q) {
		int lo = 0, hi = L;
		while (lo < hi) {
			int mid = (lo + hi + 1) / 2;
			if (vhash(p, 0, mid) == vhash(q, 0, mid)) lo = mid;
			else hi = mid - 1;
		}
		return lo;
	};
	auto cmpVV = [&](int p, int q) {
		if (p == q) return 0;
		int k = lcpVV(p, q);
		if (k >= L) return 0;
		char a = charAt(p, k), b = charAt(q, k);
		return a < b ? -1 : (a > b ? 1 : 0);
	};
	int bestLow = -1, bestHigh = -1;
	for (int p = 0; p <= m; p++) {
		int c = cmpVS(p);
		if (c == 0) { // exact hit
			cout << build(p) << "\n";
			return 0;
		}
		if (c < 0) {
			if (bestLow < 0 || cmpVV(p, bestLow) > 0) bestLow = p;
		} else {
			if (bestHigh < 0 || cmpVV(p, bestHigh) < 0) bestHigh = p;
		}
	}
	auto sub = [&](const string& A, const string& B) { // A >= B, same length
		string r = A;
		int borrow = 0;
		for (int i = L - 1; i >= 0; i--) {
			int d = (r[i] - '0') - borrow - (B[i] - '0');
			if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
			r[i] = char('0' + d);
		}
		size_t nz = r.find_first_not_of('0');
		return nz == string::npos ? string("0") : r.substr(nz);
	};
	if (bestLow < 0) { cout << build(bestHigh) << "\n"; return 0; }
	if (bestHigh < 0) { cout << build(bestLow) << "\n"; return 0; }
	string lowStr = build(bestLow), highStr = build(bestHigh);
	string dLow = sub(S, lowStr);
	string dHigh = sub(highStr, S);
	bool pickLow = dLow.size() < dHigh.size() || (dLow.size() == dHigh.size() && dLow <= dHigh);
	cout << (pickLow ? lowStr : highStr) << "\n";
	return 0;
}
