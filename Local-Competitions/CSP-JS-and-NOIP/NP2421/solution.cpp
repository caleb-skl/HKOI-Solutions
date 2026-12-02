// NP2421 編輯字符串 (edit)
// matches = n - ones1 - ones2 + 2 * (overlap of ones),
// so maximise the positions where both strings have 1.
// Sweep the cells of the common refinement of the two
// block partitions (fixed positions are singleton
// blocks). In a cell of size sz, string 1 places a of
// its block's remaining ones and string 2 places b;
// feasibility forces a into [lo1, hi1] (enough room must
// remain in the block) and b into [lo2, hi2]. Greedy:
// if the ranges share a value, place a = b = min(hi1,
// hi2) (match as many as possible now); otherwise the
// side whose range is lower places its hi and the other
// its lo. Optimal by exchange on the chain.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("edit.in", "r", stdin)) return 0;
	if (!freopen("edit.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n;
		string s1, s2, t1, t2;
		cin >> n >> s1 >> s2 >> t1 >> t2;
		long long ones1 = 0, ones2 = 0;
		for (char c : s1) ones1 += (c == '1');
		for (char c : s2) ones2 += (c == '1');
		// block end (exclusive) and block ones for each string
		vector<int> end1(n), end2(n);
		vector<int> bon1(n), bon2(n);
		for (int rep = 0; rep < 2; rep++) {
			const string &s = rep == 0 ? s1 : s2;
			const string &t = rep == 0 ? t1 : t2;
			vector<int> &en = rep == 0 ? end1 : end2;
			vector<int> &bo = rep == 0 ? bon1 : bon2;
			int i = 0;
			while (i < n) {
				int j = i;
				int cnt = 0;
				if (t[i] == '0') {
					cnt = (s[i] == '1');
					j = i + 1;
				} else {
					while (j < n && t[j] == '1') { cnt += (s[j] == '1'); j++; }
				}
				for (int k = i; k < j; k++) { en[k] = j; bo[k] = cnt; }
				i = j;
			}
		}
		long long overlap = 0;
		int i = 0;
		long long r1 = bon1[0], r2 = bon2[0];
		while (i < n) {
			int cellEnd = min(end1[i], end2[i]);
			long long sz = cellEnd - i;
			long long room1after = end1[i] - cellEnd;
			long long room2after = end2[i] - cellEnd;
			long long lo1 = max(0LL, r1 - room1after), hi1 = min(sz, r1);
			long long lo2 = max(0LL, r2 - room2after), hi2 = min(sz, r2);
			long long a, b;
			if (max(lo1, lo2) <= min(hi1, hi2)) {
				a = b = min(hi1, hi2);
			} else if (hi1 < lo2) {
				a = hi1; b = lo2;
			} else {
				a = lo1; b = hi2;
			}
			overlap += min(a, b);
			r1 -= a; r2 -= b;
			i = cellEnd;
			if (i < n) {
				if (end1[i - 1] == i) r1 = bon1[i];
				if (end2[i - 1] == i) r2 = bon2[i];
			}
		}
		cout << (n - ones1 - ones2 + 2 * overlap) << "\n";
	}
	return 0;
}
