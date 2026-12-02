// NP2404 接龍 (chain)
// A_t(v) = set of possible last-round persons over all
// r-round games ending at value v, capped as NONE / {p} /
// MANY (>= 2 distinct). The cap is a sufficient statistic:
// a person p' can play the next round from v iff A_t(v) is
// not exactly {p'} (and not NONE).
// Transition: for person p, scan S_p with a sliding window
// of start positions [j-k+1, j-1]; if the window contains a
// start value x with A_t(x) usable by p (MANY, or {p'} with
// p' != p), then p contributes to A_{t+1}(S_p[j]).
// Round 1 is the same transition from A_0(1) = MANY,
// A_0(x != 1) = NONE. O(maxR * (sum l + V)) per dataset.
#include <bits/stdc++.h>
using namespace std;
const int NONE = -1;
const int MANY = -2;

int main() {
	if (!freopen("chain.in", "r", stdin)) return 0;
	if (!freopen("chain.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	const int V = 200000;
	vector<int> cur(V + 1), nxt(V + 1);
	while (T--) {
		int n, q;
		int k;
		cin >> n >> k >> q;
		vector<vector<int>> S(n);
		for (int i = 0; i < n; i++) {
			int l; cin >> l;
			S[i].resize(l);
			for (int j = 0; j < l; j++) cin >> S[i][j];
		}
		vector<pair<int, int>> queries(q);
		int maxR = 0;
		for (int i = 0; i < q; i++) {
			cin >> queries[i].first >> queries[i].second;
			maxR = max(maxR, queries[i].first);
		}
		vector<vector<char>> ans(maxR + 1, vector<char>(V + 1, 0));
		fill(cur.begin(), cur.end(), NONE);
		cur[1] = MANY; // virtual round 0
		for (int round = 1; round <= maxR; round++) {
			fill(nxt.begin(), nxt.end(), NONE);
			bool any = false;
			for (int p = 0; p < n; p++) {
				const vector<int> &s = S[p];
				int l = (int)s.size();
				int cntAllowed = 0;
				auto allowed = [&](int x) {
					int a = cur[x];
					return a == MANY || (a >= 0 && a != p);
				};
				for (int j = 0; j < l; j++) {
					int add = j - 1;
					if (add >= 0 && allowed(s[add])) cntAllowed++;
					int rem = j - k;
					if (rem >= 0 && allowed(s[rem])) cntAllowed--;
					if (cntAllowed > 0) {
						int w = s[j];
						int &slot = nxt[w];
						if (slot == NONE) { slot = p; any = true; }
						else if (slot >= 0 && slot != p) slot = MANY;
					}
				}
			}
			for (int v = 1; v <= V; v++)
				if (nxt[v] != NONE) ans[round][v] = 1;
			cur.swap(nxt);
			if (!any) {
				// later rounds stay empty
				for (int r2 = round + 1; r2 <= maxR; r2++)
					; // ans already 0
				break;
			}
		}
		for (auto &qu : queries) {
			int r = qu.first, c = qu.second;
			cout << (int)ans[r][c] << '\n';
		}
	}
	return 0;
}
