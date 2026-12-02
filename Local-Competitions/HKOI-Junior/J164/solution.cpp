// J164 Candy Factory: hiring robot i for t >= 1 hours yields
// P_i + t * S_i. Write v_i = P_i + S_i for the first hour; extra
// hours yield S_i each, so in an optimal plan every extra hour
// goes to a used robot with maximum S. For a designated max-rate
// robot r (rate s = S_r), the total is H * s + (v_r - s) plus the
// sum of (v_i - s) over the other used robots, so take exactly
// the eligible robots (S_i <= s) with the largest positive
// v_i - s, at most H - 1 of them. Sweep r in ascending S order,
// maintaining Fenwick trees (count and sum) over compressed v_i
// of all robots with S_i <= s, with r temporarily removed when
// evaluating its candidate.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Fenwick {
	int n;
	vector<i64> bit;
	Fenwick(int n = 0): n(n), bit(n + 1, 0) {}
	void add(int idx, i64 delta) { for (; idx <= n; idx += idx & -idx) bit[idx] += delta; }
	i64 sumPrefix(int idx) const { i64 s = 0; for (; idx > 0; idx -= idx & -idx) s += bit[idx]; return s; }
	// smallest idx with prefix sum >= k (k >= 1, prefix total >= k)
	int kth(i64 k) const {
		int idx = 0, pw = 1;
		while ((pw << 1) <= n) pw <<= 1;
		for (int step = pw; step; step >>= 1) {
			int nxt = idx + step;
			if (nxt <= n && bit[nxt] < k) { k -= bit[nxt]; idx = nxt; }
		}
		return idx + 1;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	i64 H;
	if (!(cin >> N >> H)) return 0;
	struct Robo { i64 P, S, v; };
	vector<Robo> rs(N);
	vector<i64> allv;
	for (int i = 0; i < N; i++) {
		cin >> rs[i].P >> rs[i].S;
		rs[i].v = rs[i].P + rs[i].S;
		allv.push_back(rs[i].v);
	}
	sort(allv.begin(), allv.end());
	allv.erase(unique(allv.begin(), allv.end()), allv.end());
	auto vidx = [&](i64 v) { return (int)(lower_bound(allv.begin(), allv.end(), v) - allv.begin()) + 1; };
	sort(rs.begin(), rs.end(), [](const Robo& a, const Robo& b) { return a.S < b.S; });
	Fenwick bitC((int)allv.size()), bitS((int)allv.size());
	i64 ans = 0;
	int i = 0;
	while (i < N) {
		int j = i;
		while (j < N && rs[j].S == rs[i].S) j++;
		for (int t = i; t < j; t++) {
			bitC.add(vidx(rs[t].v), 1);
			bitS.add(vidx(rs[t].v), rs[t].v);
		}
		for (int t = i; t < j; t++) {
			i64 s = rs[t].S;
			int vi = vidx(rs[t].v);
			bitC.add(vi, -1);
			bitS.add(vi, -rs[t].v);
			i64 totC = bitC.sumPrefix((int)allv.size());
			i64 totS = bitS.sumPrefix((int)allv.size());
			// robots with v > s
			int leIdx = (int)(upper_bound(allv.begin(), allv.end(), s) - allv.begin()); // count of values <= s
			i64 cntPos = totC - bitC.sumPrefix(leIdx);
			i64 sumPos = totS - bitS.sumPrefix(leIdx);
			i64 taken = min(cntPos, H - 1);
			i64 sumTaken = 0;
			if (taken > 0) {
				if (taken == cntPos) sumTaken = sumPos;
				else {
					// sum of the 'taken' largest v in the pool
					i64 exclude = totC - taken;
					int idx = bitC.kth(exclude + 1);
					i64 sumSmall = bitS.sumPrefix(idx - 1) + (exclude - bitC.sumPrefix(idx - 1)) * allv[idx - 1];
					sumTaken = totS - sumSmall;
				}
			}
			__int128 cand = (__int128)H * s + rs[t].P + (sumTaken - taken * s);
			if (cand > ans) ans = (i64)cand;
			bitC.add(vi, 1);
			bitS.add(vi, rs[t].v);
		}
		i = j;
	}
	cout << ans << "\n";
	return 0;
}
