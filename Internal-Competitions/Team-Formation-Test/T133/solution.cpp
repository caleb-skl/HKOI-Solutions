// T133 Polary's Busiest Day
// Party i runs [S_i, E_i]; attending it means being present for one
// continuous sub-interval of at least half its length inside it.
// Attended intervals must be pairwise non-overlapping (touching is
// allowed). Decide whether all parties can be attended.
// Use exactly half length L_i = (E_i - S_i)/2 (longer never helps):
// every attendance interval then contains the party midpoint M_i,
// so in any feasible schedule the intervals appear in midpoint
// order (an interval containing a larger midpoint cannot precede
// one containing a smaller midpoint), and parties sharing a
// midpoint are adjacent -- at most two of them can be attended,
// since three intervals through one point must overlap. For a
// fixed order, earliest placement is optimal. So: sort by M_i and
// place greedily; for a pair sharing a midpoint try both orders
// (the first must start exactly at its S_i to end by M_i; if both
// orders work, the longer party goes first to minimise the pair's
// end). All arithmetic in doubled coordinates stays integral.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	struct Party { long long S2, M2, L2; }; // doubled S, midpoint, half-length
	vector<Party> ps(n);
	for (int i = 0; i < n; i++) {
		long long S, E;
		cin >> S >> E;
		ps[i] = {2 * S, S + E, E - S};
	}
	sort(ps.begin(), ps.end(), [](const Party& x, const Party& y) { return x.M2 < y.M2; });
	long long prevEnd = LLONG_MIN / 4;
	int i = 0;
	while (i < n) {
		int j = i;
		while (j < n && ps[j].M2 == ps[i].M2) j++;
		int cnt = j - i;
		if (cnt >= 3) { cout << "NO\n"; return 0; }
		if (cnt == 1) {
			long long start = max(ps[i].S2, prevEnd);
			if (start > ps[i].M2) { cout << "NO\n"; return 0; }
			prevEnd = start + ps[i].L2;
		} else {
			// try both orders; each order: earliest placement
			long long bestEnd = LLONG_MAX;
			for (int ord = 0; ord < 2; ord++) {
				const Party& A = ps[i + ord];
				const Party& B = ps[i + 1 - ord];
				long long sa = max(A.S2, prevEnd);
				if (sa > A.M2) continue;
				long long sb = max(B.S2, sa + A.L2);
				if (sb > B.M2) continue;
				bestEnd = min(bestEnd, sb + B.L2);
			}
			if (bestEnd == LLONG_MAX) { cout << "NO\n"; return 0; }
			prevEnd = bestEnd;
		}
		i = j;
	}
	cout << "YES\n";
	return 0;
}
