// J173 Fibonacci Word: F_1 = "0", F_2 = "01", F_n = F_{n-1} F_{n-2},
// lengths grow like Fibonacci numbers (capped at 4e18). For each
// distinct query pattern W (|W| <= 10), precompute cntFull[n] =
// occurrences of W in all of F_n, using the first/last |W| - 1
// characters of each F_n for junction crossings. A query asks for
// occurrences inside F[L..R]: those ending by R minus those ending
// before L (both by recursion down the F_n decomposition), minus
// the at most |W| - 1 occurrences that straddle L, checked directly
// with a character-access recursion.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF64 = (i64)4e18;

int MAXN;
vector<i64> LEN;
vector<string> PREF, SUFF; // up to 9 chars

char charAt(i64 pos) { // 1-indexed, pos <= 1e18
	int n = 1;
	while (LEN[n] < pos) n++;
	while (n > 2) {
		if (pos <= LEN[n - 1]) n = n - 1;
		else { pos -= LEN[n - 1]; n = n - 2; }
	}
	if (n == 1) return '0';
	return string("01")[pos - 1];
}

// occurrences of W fully inside the first X chars of F_n (X <= LEN[n])
i64 solveRec(int n, i64 X, const string& W, const vector<i64>& cntFull) {
	if (X < (i64)W.size()) return 0;
	if (n <= 2) {
		string s = (n == 1 ? string("0") : string("01"));
		i64 c = 0;
		for (i64 p = 0; p + (i64)W.size() <= X; p++)
			if (s.compare(p, W.size(), W) == 0) c++;
		return c;
	}
	if (X <= LEN[n - 1]) return solveRec(n - 1, X, W, cntFull);
	i64 res = cntFull[n - 1] + solveRec(n - 2, X - LEN[n - 1], W, cntFull);
	// straddles across the junction at LEN[n-1], fully inside prefix
	i64 m = W.size();
	i64 junction = LEN[n - 1];
	i64 pLo = max(1LL, junction - m + 2);
	i64 pHi = min(junction, X - m + 1);
	if (pLo <= pHi) {
		i64 sufLen = min<i64>(m - 1, LEN[n - 1]);
		string window = SUFF[n - 1].substr(SUFF[n - 1].size() - (size_t)sufLen) + PREF[n - 2].substr(0, (size_t)(m - 1));
		i64 wStart = junction - sufLen + 1; // position of window[0]
		for (i64 p = pLo; p <= pHi; p++) {
			i64 off = p - wStart;
			if (off >= 0 && off + (i64)W.size() <= (i64)window.size() && window.compare((size_t)off, W.size(), W) == 0) res++;
		}
	}
	return res;
}

// occurrences of W with end position <= X in the infinite word
i64 prefEnd(i64 X, const string& W, const vector<i64>& cntFull) {
	if (X < (i64)W.size()) return 0;
	int n = 1;
	while (LEN[n] < X) n++;
	return solveRec(n, X, W, cntFull);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	LEN = {0, 1, 2};
	while (LEN.back() < INF64 / 2) {
		i64 a = LEN[LEN.size() - 1], b = LEN[LEN.size() - 2];
		__int128 s = (__int128)a + b;
		LEN.push_back(s > INF64 ? INF64 : (i64)s);
	}
	MAXN = (int)LEN.size() - 1;
	PREF.assign(MAXN + 1, "");
	SUFF.assign(MAXN + 1, "");
	PREF[1] = SUFF[1] = "0";
	if (MAXN >= 2) PREF[2] = SUFF[2] = "01";
	for (int n = 3; n <= MAXN; n++) {
		string p = PREF[n - 1] + PREF[n - 2];
		PREF[n] = p.substr(0, min<size_t>(9, p.size()));
		string s = SUFF[n - 1] + SUFF[n - 2];
		SUFF[n] = s.substr(s.size() - min<size_t>(9, s.size()));
	}
	int Q;
	if (!(cin >> Q)) return 0;
	struct Query { i64 L, R; string W; };
	vector<Query> queries(Q);
	map<string, vector<int>> byPattern;
	for (int i = 0; i < Q; i++) {
		cin >> queries[i].L >> queries[i].R >> queries[i].W;
		byPattern[queries[i].W].push_back(i);
	}
	vector<i64> answers(Q);
	for (auto& kv : byPattern) {
		const string& W = kv.first;
		i64 m = W.size();
		vector<i64> cntFull(MAXN + 1, 0);
		cntFull[1] = (W == "0") ? 1 : 0;
		if (MAXN >= 2) {
			string s = "01";
			for (i64 p = 0; p + m <= 2; p++) if (s.compare(p, m, W) == 0) cntFull[2]++;
		}
		for (int n = 3; n <= MAXN; n++) {
			__int128 c = (__int128)cntFull[n - 1] + cntFull[n - 2];
			i64 junction = LEN[n - 1];
			i64 sufLen = min<i64>(m - 1, LEN[n - 1]);
			string window = SUFF[n - 1].substr(SUFF[n - 1].size() - (size_t)sufLen) + PREF[n - 2].substr(0, (size_t)(m - 1));
			i64 wStart = junction - sufLen + 1;
			for (i64 p = junction - m + 2; p <= junction; p++) {
				if (p < 1) continue;
				i64 off = p - wStart;
				if (off >= 0 && off + (i64)W.size() <= (i64)window.size() && window.compare((size_t)off, W.size(), W) == 0) c++;
			}
			cntFull[n] = c > INF64 ? INF64 : (i64)c;
		}
		for (int qi : kv.second) {
			i64 L = queries[qi].L, R = queries[qi].R;
			i64 ans = prefEnd(R, W, cntFull) - prefEnd(L - 1, W, cntFull);
			// subtract occurrences starting before L but ending in [L, R]
			for (i64 p = max<i64>(1, L - m + 1); p <= L - 1; p++) {
				if (p + m - 1 > R) continue;
				bool ok = true;
				for (i64 j = 0; j < m; j++) if (charAt(p + j) != W[j]) { ok = false; break; }
				if (ok) ans--;
			}
			answers[qi] = ans;
		}
	}
	for (int i = 0; i < Q; i++) cout << answers[i] << "\n";
	return 0;
}
