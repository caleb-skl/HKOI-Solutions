// T054 Guess — find X in [1, N] with comparison queries (? Y -> 0 if
// X >= Y, 1 if X < Y) where at most M replies are lies; at most 1000
// queries.
//
// Two regimes:
//  - If (2M+1) * ceil(log2 N) <= 1000, binary search where every question
//    is repeated 2M+1 times and decided by majority (at most M lies in
//    total, so the majority of each question is always truthful).
//  - Otherwise, keep for each lie level l the set S_l of values consistent
//    with exactly l lies (disjoint intervals), query near the weighted
//    median of the candidate mass, and stop when one candidate remains.
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF64 = (i64)4e18;

int queriesUsed = 0;
int ask(i64 Y) {
	cout << "? " << Y << "\n" << flush;
	queriesUsed++;
	int r;
	cin >> r;
	return r;
}
void answer(i64 Z) {
	cout << "! " << Z << "\n" << flush;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 N, M;
	if (!(cin >> N >> M)) return 0;
	if (N == 1) { answer(1); return 0; }
	int bits = 0;
	while ((1LL << bits) < N && bits < 62) bits++;
	if ((2 * M + 1) * (i64)bits <= 1000) {
		int reps = (int)(2 * M + 1);
		auto queryMajority = [&](i64 Y) {
			int ones = 0;
			for (int i = 0; i < reps; i++) ones += ask(Y);
			return ones * 2 > reps ? 1 : 0;
		};
		i64 lo = 1, hi = N;
		while (lo < hi) {
			i64 mid = lo + (hi - lo + 1) / 2;
			if (queryMajority(mid) == 0) lo = mid; // X >= mid
			else hi = mid - 1;                     // X < mid
		}
		answer(lo);
		return 0;
	}
	// Interval DP over lie levels.
	int L = (int)min<i64>(M, 1000);
	vector<vector<pair<i64, i64>>> S(L + 1), T(L + 1);
	S[0] = {{1, N}};
	auto intersectHalf = [](const vector<pair<i64, i64>>& v, i64 a, i64 b) {
		vector<pair<i64, i64>> out;
		for (auto& p : v) {
			i64 l = max(p.first, a), r = min(p.second, b);
			if (l <= r) out.push_back({l, r});
		}
		return out;
	};
	auto unite = [](const vector<pair<i64, i64>>& A, const vector<pair<i64, i64>>& B) {
		vector<pair<i64, i64>> all = A;
		all.insert(all.end(), B.begin(), B.end());
		sort(all.begin(), all.end());
		vector<pair<i64, i64>> out;
		for (auto& p : all) {
			if (!out.empty() && p.first <= out.back().second + 1)
				out.back().second = max(out.back().second, p.second);
			else out.push_back(p);
		}
		return out;
	};
	auto totalCount = [&]() {
		i64 t = 0;
		for (auto& lv : S) for (auto& p : lv) t += p.second - p.first + 1;
		return t;
	};
	// Berlekamp weights: with q queries left after this one, a value that
	// has used l lies has weight V(q, M - l) = sum_{i<=M-l} C(q, i).
	vector<long double> wgt(L + 1);
	auto computeWeights = [&](int qAfter) {
		int e = (int)min<i64>(M, qAfter);
		vector<long double> comb(qAfter + 1);
		comb[0] = 1;
		for (int i = 1; i <= qAfter; i++) comb[i] = comb[i - 1] * (qAfter - i + 1) / i;
		vector<long double> V(qAfter + 2, 0);
		for (int i = 0; i <= qAfter; i++) V[i + 1] = V[i] + comb[i];
		for (int l = 0; l <= L; l++) {
			i64 rem = M - l;
			if (rem < 0) wgt[l] = 0;
			else if (rem >= qAfter) wgt[l] = V[qAfter + 1];
			else wgt[l] = V[(size_t)rem + 1];
		}
		(void)e;
	};
	while (queriesUsed < 976 && totalCount() > 1) {
		computeWeights(1000 - queriesUsed - 1);
		// sweep segments of constant weight density; find Y whose
		// below-mass first reaches half of the total weight
		vector<pair<i64, long double>> ev;
		long double W = 0;
		for (int l = 0; l <= L; l++) {
			if (wgt[l] == 0) continue;
			for (auto& p : S[l]) {
				ev.push_back({p.first, wgt[l]});
				ev.push_back({p.second + 1, -wgt[l]});
				W += wgt[l] * (long double)(p.second - p.first + 1);
			}
		}
		sort(ev.begin(), ev.end());
		long double acc = 0, dens = 0;
		i64 Y = N;
		for (size_t i = 0; i < ev.size();) {
			i64 pos = ev[i].first;
			while (i < ev.size() && ev[i].first == pos) { dens += ev[i].second; i++; }
			i64 nxt = (i < ev.size() ? ev[i].first : N + 1);
			if (dens <= 0) continue;
			i64 segEnd = min(nxt - 1, N);
			if (segEnd < pos) continue;
			long double segMass = dens * (long double)(segEnd - pos + 1);
			if (acc + segMass >= W / 2) {
				i64 need = (i64)ceill((W / 2 - acc) / dens);
				if (need < 1) need = 1;
				Y = pos + need - 1;
				break;
			}
			acc += segMass;
		}
		if (Y < 2) Y = 2;
		if (Y > N) Y = N;
		int r = ask(Y);
		i64 ca, cb, ia, ib; // consistent / inconsistent ranges
		if (r == 0) { ca = Y; cb = N; ia = 1; ib = Y - 1; }
		else { ca = 1; cb = Y - 1; ia = Y; ib = N; }
		for (int l = 0; l <= L; l++) {
			auto keep = intersectHalf(S[l], ca, cb);
			vector<pair<i64, i64>> up;
			if (l > 0) up = intersectHalf(S[l - 1], ia, ib);
			T[l] = unite(keep, up);
		}
		S.swap(T);
		// safety valve: merge closest intervals if a level explodes
		for (int l = 0; l <= L; l++) {
			while (S[l].size() > 2048) {
				int bi = 0;
				i64 bg = INF64;
				for (size_t i = 0; i + 1 < S[l].size(); i++) {
					i64 gap = S[l][i + 1].first - S[l][i].second;
					if (gap < bg) { bg = gap; bi = (int)i; }
				}
				S[l][bi].second = S[l][bi + 1].second;
				S[l].erase(S[l].begin() + bi + 1);
			}
		}
	}
	// Finishing phase: adjacent candidates (e.g. X-1 vs X) can only be
	// separated by queries at their boundary, which the median strategy
	// may never ask. Take the most plausible candidates (lowest lie
	// levels) and separate them directly with the remaining queries.
	{
		int lmin = -1;
		for (int l = 0; l <= L; l++) if (!S[l].empty()) { lmin = l; break; }
		if (lmin >= 0) {
			i64 cnt = 0;
			for (int l = lmin; l <= min(L, lmin + 2); l++)
				for (auto& p : S[l]) cnt += p.second - p.first + 1;
			vector<pair<i64, int>> cand; // (value, lies)
			if (cnt <= 256) {
				for (int l = lmin; l <= min(L, lmin + 2); l++) {
					for (auto& p : S[l]) {
						for (i64 v = p.first; v <= p.second; v++)
							cand.push_back({v, l});
					}
				}
			}
			sort(cand.begin(), cand.end());
			cand.erase(unique(cand.begin(), cand.end(),
				[](const pair<i64, int>& a, const pair<i64, int>& b) { return a.first == b.first; }),
				cand.end());
			while (queriesUsed < 1000 && cand.size() > 1) {
				int best = INT_MAX;
				for (auto& c : cand) best = min(best, c.second);
				vector<i64> group;
				for (auto& c : cand) if (c.second == best) group.push_back(c.first);
				if (group.size() == 1) break;
				i64 Y = group[group.size() / 2];
				if (Y < 1) Y = 1;
				if (Y > N) Y = N;
				int r = ask(Y);
				vector<pair<i64, int>> nxt;
				for (auto& c : cand) {
					bool inconsistent = (r == 0 && c.first < Y) || (r == 1 && c.first >= Y);
					int lies = c.second + (inconsistent ? 1 : 0);
					if (lies <= M) nxt.push_back({c.first, lies});
				}
				cand.swap(nxt);
				if (cand.empty()) break;
			}
			if (!cand.empty()) {
				sort(cand.begin(), cand.end(),
					[](const pair<i64, int>& a, const pair<i64, int>& b) { return a.second < b.second; });
				answer(cand[0].first);
				return 0;
			}
		}
	}
	// guess: a value from the lowest nonempty lie level
	for (int l = 0; l <= L; l++) if (!S[l].empty()) {
		answer(S[l][0].first);
		return 0;
	}
	answer(1);
	return 0;
}
