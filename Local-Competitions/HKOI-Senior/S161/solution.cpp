// S161 Military Training
// The command string rotates, so at time t = qK + s the position is
// p0 + q*D + o_s, where o_s is the displacement of the first s commands
// and D = o_K is the per-period drift. The statement guarantees the
// position at time K differs from the start, so D != (0,0) and the walk
// eventually exits. For each phase s the positions over q form an
// arithmetic progression along D; the first exit time follows from the
// per-phase first out-of-bounds q. Visits to one square come from
// phases on the same line parallel to D with the same residue modulo
// D.D; on such a line each phase covers an interval of the line
// coordinate, and the answer is the maximum interval overlap.
// (The visit at time 0 does not count: phase 0's interval starts at
// q = 1.)
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int64 N;
	int K;
	if (!(cin >> N >> K)) return 0;
	int64 r0, c0;
	cin >> r0 >> c0;
	string S;
	cin >> S;
	vector<int64> orow(K + 1, 0), ocol(K + 1, 0);
	for (int i = 0; i < K; i++) {
		orow[i + 1] = orow[i];
		ocol[i + 1] = ocol[i];
		if (S[i] == 'U') orow[i + 1]--;
		else if (S[i] == 'D') orow[i + 1]++;
		else if (S[i] == 'L') ocol[i + 1]--;
		else if (S[i] == 'R') ocol[i + 1]++;
	}
	int64 dr = orow[K], dc = ocol[K];
	// first q >= 0 with coord0 + q*drift outside [1, N]
	auto firstOut = [&](int64 coord0, int64 drift) -> int64 {
		if (drift == 0) return (coord0 >= 1 && coord0 <= N) ? INF64 : 0;
		if (coord0 < 1 || coord0 > N) return 0;
		if (drift > 0) return (N - coord0) / drift + 1;
		return (coord0 - 1) / (-drift) + 1;
	};
	vector<int64> qOut(K);
	int64 qStar = INF64;
	int sStar = -1;
	for (int s = 0; s < K; s++) {
		int64 qo = min(firstOut(r0 + orow[s], dr), firstOut(c0 + ocol[s], dc));
		qOut[s] = qo;
		if (qo < qStar) { qStar = qo; sStar = s; }
	}
	// group key: (cross(o_s, D), mu_s mod (D.D)); interval in line coord
	int64 DD = dr * dr + dc * dc;
	map<pair<int64,int64>, vector<pair<int64,int64>>> groups;
	for (int s = 0; s < K; s++) {
		int64 qTime = (s < sStar) ? qStar : qStar - 1;
		int64 qEff = min(qOut[s] - 1, qTime);
		int64 qLo = (s == 0) ? 1 : 0; // exclude the time-0 visit
		if (qEff < qLo) continue;
		int64 cross = orow[s] * dc - ocol[s] * dr;
		int64 mu = orow[s] * dr + ocol[s] * dc;
		int64 residue = ((mu % DD) + DD) % DD;
		int64 lam = (mu - residue) / DD; // line coordinate at q = 0
		groups[{cross, residue}].push_back({lam + qLo, lam + qEff});
	}
	int answer = 0;
	vector<pair<int64,int>> ev;
	for (auto &kv : groups) {
		ev.clear();
		for (auto &in : kv.second) {
			ev.push_back({in.first, +1});
			ev.push_back({in.second + 1, -1});
		}
		sort(ev.begin(), ev.end());
		int cur = 0;
		for (size_t i = 0; i < ev.size(); ) {
			size_t j = i;
			while (j < ev.size() && ev[j].first == ev[i].first) {
				cur += ev[j].second;
				j++;
			}
			answer = max(answer, cur);
			i = j;
		}
	}
	cout << answer << "\n";
	return 0;
}
