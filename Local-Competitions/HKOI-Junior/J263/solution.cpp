// J263 Spot-Check Debugging.
// Each buggy interval's remaining set is always a suffix [l_i, V_i]:
// a day with offset t finds the first interval whose [l_i, V_i] contains
// a line x = t (mod S), x >= l_i, fixes [l_i, x] (count x - l_i + 1) and
// sets l_i = x + 1. Simulation is driven by hit days only:
//  - per-residue interval pointers (monotone) find each day's target;
//  - a DSU/set over the cyclic offset schedule skips dead residues;
//  - long-regime fast-forward: while the earliest live interval i has
//    V_i - l_i >= S - 1, every day hits i, and after the first day the
//    counts follow the fixed pattern ((T_j - T_{j-1} - 1) mod S) + 1,
//    so whole periods are skipped and recorded as periodic segments.
// Queries are answered from explicit hit-day records plus segments;
// any other day fixed 0 lines.
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	int64 L;
	if (!(cin >> N >> L)) return 0;
	vector<int64> U(N + 2), V(N + 2), ell(N + 2);
	for (int i = 1; i <= N; i++) { cin >> U[i] >> V[i]; ell[i] = U[i]; }
	int64 S;
	int P;
	cin >> S >> P;
	vector<int64> T(P);
	for (int i = 0; i < P; i++) cin >> T[i];
	int Q;
	cin >> Q;
	vector<int64> qday(Q);
	int64 maxDay = 0;
	for (int i = 0; i < Q; i++) { cin >> qday[i]; maxDay = max(maxDay, qday[i]); }

	auto modS = [&](int64 x) -> int64 { int64 r = x % S; return r < 0 ? r + S : r; };
	auto cand = [&](int i, int64 t) -> int64 { return ell[i] + modS(t - ell[i]); };

	// distinct residues -> pointer (interval index), and their phases
	unordered_map<int64, int> ptr;
	unordered_map<int64, vector<int>> phasesOf;
	for (int i = 0; i < P; i++) {
		if (!ptr.count(T[i])) ptr[T[i]] = 1;
		phasesOf[T[i]].push_back(i);
	}
	set<int> alivePhases;
	for (int i = 0; i < P; i++) alivePhases.insert(i);
	// pointer bookkeeping for the minimum live pointer
	unordered_map<int, int> cntPtr;
	set<int> ptrSet;
	for (auto& kv : ptr) { cntPtr[kv.second]++; ptrSet.insert(kv.second); }
	auto movePtr = [&](int64 t, int to) {
		int from = ptr[t];
		if (from == to) return;
		if (--cntPtr[from] == 0) ptrSet.erase(from);
		cntPtr[to]++;
		ptrSet.insert(to);
		ptr[t] = to;
	};
	auto advancePtr = [&](int64 t) {
		int p = ptr[t];
		while (p <= N && cand(p, t) > V[p]) p++;
		movePtr(t, p);
		return p;
	};

	struct Segment { int64 startDay; int64 periods; vector<int64> pattern; }; // pattern by phase
	vector<pair<int64, int64>> explicitDays; // (day, count), chronological
	vector<Segment> segments;

	int64 D = 1;
	const int64 ITER_CAP = 30000000;
	int64 iter = 0;
	vector<int64> pattern(P);
	while (!alivePhases.empty() && D <= maxDay && iter < ITER_CAP) {
		iter++;
		int phi = (int)((D - 1) % P);
		auto it = alivePhases.lower_bound(phi);
		int evPhi;
		int64 skip;
		if (it != alivePhases.end()) { evPhi = *it; skip = evPhi - phi; }
		else { evPhi = *alivePhases.begin(); skip = (P - phi) + evPhi; }
		D += skip;
		if (D > maxDay) break;
		int64 t = T[evPhi];
		int p = advancePtr(t);
		if (p > N) {
			// residue t is dead forever
			for (int ph : phasesOf[t]) alivePhases.erase(ph);
			continue;
		}
		int i = p;
		int64 X = cand(i, t);
		int64 cnt = X - ell[i] + 1;
		explicitDays.push_back({D, cnt});
		ell[i] = X + 1;
		D++;
		// long-regime fast-forward on interval i
		if (!ptrSet.empty() && *ptrSet.begin() == i && V[i] - ell[i] >= S - 1) {
			for (int ph = 0; ph < P; ph++) {
				int prev = (ph - 1 + P) % P;
				pattern[ph] = modS(T[ph] - T[prev] - 1) + 1;
			}
			int64 A = 0;
			for (auto v : pattern) A += v;
			if (A > 0) {
				int64 k = (V[i] - ell[i] - (S - 1)) / A;
				if (k >= 1) {
					segments.push_back({D, k, pattern});
					ell[i] += k * A;
					D += k * (int64)P;
				}
			}
		}
	}

	vector<int64> ans(Q, 0);
	// explicit days: chronological; build a map for lookup
	unordered_map<int64, int64> dayMap;
	dayMap.reserve(explicitDays.size() * 2 + 10);
	for (auto& pr : explicitDays) dayMap[pr.first] = pr.second;
	// segments are chronological and disjoint: sweep queries in day order
	vector<int> order(Q);
	iota(order.begin(), order.end(), 0);
	sort(order.begin(), order.end(), [&](int a, int b) { return qday[a] < qday[b]; });
	size_t sIdx = 0;
	for (int qi : order) {
		int64 d = qday[qi];
		auto it = dayMap.find(d);
		if (it != dayMap.end()) { ans[qi] = it->second; continue; }
		while (sIdx < segments.size() && d >= segments[sIdx].startDay + segments[sIdx].periods * (int64)P) sIdx++;
		if (sIdx < segments.size() && d >= segments[sIdx].startDay) {
			ans[qi] = segments[sIdx].pattern[(int)((d - 1) % P)];
		}
	}
	for (int qi = 0; qi < Q; qi++) {
		if (qi) cout << ' ';
		cout << ans[qi];
	}
	cout << "\n";
	return 0;
}
