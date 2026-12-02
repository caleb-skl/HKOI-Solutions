// G265 Mini Metro
// For a type with a stations on the N-cycle, the worst passenger
// travel time is (largest clockwise gap between consecutive
// stations of that type) - 1, so T = max over types of
// (maxgap - 1) >= max_i ceil(N / A_i) - 1, because the gaps of
// type i sum to N. This bound is the answer; it remains to
// exhibit an arrangement attaining it, i.e. with every type's
// gaps at most g = max_i ceil(N / A_i).
//
// Construction, in three stages:
//  1. A type with A_i * g == N ("zero slack") must have every
//     gap exactly g, so its stations form a coset of the
//     subgroup gZ in Z_N. Such types are placed on distinct
//     cosets first (there are at most g of them, since each has
//     A_i = N / g), and those positions are then fixed.
//  2. The remaining types are spread over the remaining
//     positions by the smooth weighted round-robin (deficit)
//     sequence, which attains the bound on most instances.
//  3. If some gap still exceeds g, repair by deterministic
//     simulated annealing over swaps of unfixed positions
//     (fixed-seed splitmix64), minimising the total squared
//     excess V = sum over gaps of max(0, gap - g)^2 with
//     O(log N) incremental updates, until V = 0. If the fixed
//     tight types make the remaining violations unrepairable
//     by free swaps alone, the annealing escalates: the tight
//     types are unfixed (only the zero-slack cosets stay) and
//     it resumes from the best layout found.
// The printed T is recomputed from the final arrangement.
#include <bits/stdc++.h>
using namespace std;

static int N, K;
static long long G;
static vector<int> B;
static vector<char> fixedPos;
static vector< set<int> > pos;

static long long excess(long long gap) {
	return gap > G ? (gap - G) * (gap - G) : 0;
}
static long long gapOf(int prv, int nxt) {
	long long d = (nxt - prv) % N; if (d <= 0) d += N;
	return d;
}
static long long localV(int t, int p) {
	auto &S = pos[t];
	auto it = S.find(p);
	auto itN = next(it); int nxt = (itN == S.end() ? *S.begin() : *itN);
	auto itP = (it == S.begin() ? prev(S.end()) : prev(it));
	int prv = *itP;
	return excess(gapOf(prv, p)) + excess(gapOf(p, nxt));
}
static long long removalDelta(int t, int p) {
	auto &S = pos[t];
	auto it = S.find(p);
	auto itN = next(it); int nxt = (itN == S.end() ? *S.begin() : *itN);
	auto itP = (it == S.begin() ? prev(S.end()) : prev(it));
	int prv = *itP;
	return excess(gapOf(prv, nxt)) - localV(t, p);
}
static long long insertionDelta(int t, int p) {
	auto &S = pos[t];
	if (S.empty()) return 0;
	auto it = S.lower_bound(p);
	int nxt = (it == S.end() ? *S.begin() : *it);
	int prv = (it == S.begin() ? *S.rbegin() : *prev(it));
	return excess(gapOf(prv, p)) + excess(gapOf(p, nxt)) - excess(gapOf(prv, nxt));
}
static long long totalV() {
	long long V = 0;
	for (int t = 0; t < K; t++) {
		int prev = -1, first = -1;
		for (int p : pos[t]) {
			if (prev >= 0) V += excess(p - prev);
			else first = p;
			prev = p;
		}
		if (prev >= 0) V += excess(first + N - prev);
	}
	return V;
}
struct SplitMix {
	uint64_t s;
	explicit SplitMix(uint64_t seed) : s(seed) {}
	uint64_t next() {
		uint64_t z = (s += 0x9E3779B97F4A7C15ULL);
		z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
		z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
		return z ^ (z >> 31);
	}
	int below(int n) { return (int)(next() % (uint64_t)n); }
	double uniform() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n, k;
	if (!(cin >> n >> k)) return 0;
	N = n; K = k;
	vector<long long> A(K);
	G = 0;
	for (int i = 0; i < K; i++) {
		cin >> A[i];
		G = max(G, (N + A[i] - 1) / A[i]);
	}
	B.assign(N, -1);
	fixedPos.assign(N, 0);
	// Stage 1: zero-slack types onto cosets of gZ_N.
	vector<int> zeroTypes;
	for (int i = 0; i < K; i++) if (A[i] * G == N) zeroTypes.push_back(i);
	int Z = (int)zeroTypes.size();
	vector<char> isZero(K, 0);
	for (int t : zeroTypes) isZero[t] = 1;
	if (Z > 0) {
		// residues spread over [0, G)
		for (int j = 0; j < Z; j++) {
			int t = zeroTypes[j];
			long long r = (long long)j * G / Z;
			for (long long p = r; p < N; p += G) {
				B[(size_t)p] = t;
				fixedPos[(size_t)p] = 1;
			}
		}
	}

	// Stage 1.5: g-tight types (ceil(N / A_i) == G, not already
	// placed) have all gaps in {G-1, G}; their mechanical set
	// {floor(j * N / A_i)} realises exactly that gap pattern.
	// Place them in increasing slack order, rotating the set to
	// the first offset that avoids occupied positions.
	vector<int> tightTypes;
	for (int i = 0; i < K; i++)
		if (!isZero[i] && (N + A[i] - 1) / A[i] == G) tightTypes.push_back(i);
	sort(tightTypes.begin(), tightTypes.end(), [&](int x, int y) {
		return A[x] * G - N < A[y] * G - N;
	});
	vector<char> isTight(K, 0);
	vector<char> occupied(N, 0);
	for (int p = 0; p < N; p++) if (B[p] >= 0) occupied[p] = 1;
	for (int t : tightTypes) {
		long long a = A[t];
		vector<int> mech;
		mech.reserve((size_t)a);
		for (long long j = 0; j < a; j++) mech.push_back((int)(j * N / a));
		// candidate rotations: 0..cap, then multiples of G
		long long cap = min<long long>(N - 1, 8192);
		long long chosen = -1;
		auto tryRot = [&](long long d) -> bool {
			for (int p : mech) {
				int q = p + (int)d; if (q >= N) q -= N;
				if (occupied[q]) return false;
			}
			return true;
		};
		for (long long d = 0; d <= cap && chosen < 0; d++)
			if (tryRot(d)) chosen = d;
		for (long long d = G; d < N && chosen < 0; d += G)
			if (tryRot(d)) chosen = d;
		if (chosen < 0) continue; // leave this type to SWRR + annealing
		isTight[t] = 1;
		for (int p : mech) {
			int q = p + (int)chosen; if (q >= N) q -= N;
			B[q] = t; fixedPos[q] = 1; occupied[q] = 1;
		}
	}
	// Stage 2: SWRR over the free positions for the other types.
	{
		vector<int> freeSlots;
		for (int p = 0; p < N; p++) if (B[p] < 0) freeSlots.push_back(p);
		vector<int> types;
		for (int i = 0; i < K; i++) if (!isZero[i] && !isTight[i]) types.push_back(i);
		long long total = (long long)freeSlots.size();
		if (total > 0) {
			vector<long long> credit(K, 0);
			for (long long s = 0; s < total; s++) {
				int best = -1;
				for (int i : types) {
					credit[i] += A[i];
					if (best < 0 || credit[i] > credit[best]) best = i;
				}
				B[freeSlots[(size_t)s]] = best;
				credit[best] -= total;
			}
		}
	}
	pos.assign(K, {});
	for (int p = 0; p < N; p++) pos[B[p]].insert(p);
	long long V = totalV();
	// Stage 3: annealing repair. First over the unfixed positions
	// only; if the fixed tight types leave violations that swaps
	// of free positions cannot repair (e.g. the last type fills
	// every free slot), escalate: unfix everything except the
	// zero-slack cosets and anneal again from the best layout.
	SplitMix rng(0xC0FFEE123456789ULL);
	long long bestV = V;
	vector<int> bestB = B;
	auto anneal = [&](const vector<int> &freeSlots, long long iters, int rounds) {
		int F = (int)freeSlots.size();
		if (F == 0 || bestV == 0) return;
		B = bestB;
		pos.assign(K, {});
		for (int p = 0; p < N; p++) pos[B[p]].insert(p);
		long long curV = totalV();
		for (int round = 0; round < rounds && curV > 0; round++) {
			if (round > 0) {
				B = bestB;
				pos.assign(K, {});
				for (int p = 0; p < N; p++) pos[B[p]].insert(p);
				curV = totalV();
			}
			double T0 = 3.0, T1 = 0.01;
			for (long long it = 0; it < iters && curV > 0; it++) {
				double temp = T0 * pow(T1 / T0, (double)it / (double)iters);
				int p = freeSlots[rng.below(F)];
				int q = freeSlots[rng.below(F)];
				if (p == q) continue;
				int x = B[p], y = B[q];
				if (x == y) continue;
				long long before = localV(x, p) + localV(y, q);
				long long delta = removalDelta(x, p) + removalDelta(y, q);
				pos[x].erase(p); pos[y].erase(q);
				delta += insertionDelta(x, q) + insertionDelta(y, p);
				long long afterSim = before + delta;
				bool accept = afterSim <= before ||
				              rng.uniform() < exp(-(double)(afterSim - before) / temp);
				if (accept) {
					pos[x].insert(q); pos[y].insert(p);
					B[p] = y; B[q] = x;
					curV += delta;
					if (curV < bestV) { bestV = curV; bestB = B; }
				} else {
					pos[x].insert(p); pos[y].insert(q);
				}
			}
		}
	};
	if (V > 0) {
		long long iters = max(3000000LL, 60LL * N);
		vector<int> freeSlots;
		for (int p = 0; p < N; p++) if (!fixedPos[p]) freeSlots.push_back(p);
		anneal(freeSlots, iters, 6);
		if (bestV > 0) {
			vector<int> allFree;
			for (int p = 0; p < N; p++) if (!isZero[B[p]]) allFree.push_back(p);
			anneal(allFree, iters * 2, 6);
		}
		B = bestB;
	}
	long long T = 0;
	{
		vector<vector<int>> pp(K);
		for (int p = 0; p < N; p++) pp[B[p]].push_back(p);
		for (int t = 0; t < K; t++) {
			auto &v = pp[t];
			for (size_t i = 0; i < v.size(); i++) {
				long long gap = gapOf(v[i], v[(i + 1) % v.size()]);
				T = max(T, gap - 1);
			}
		}
	}
	cout << T << "\n";
	for (int p = 0; p < N; p++) {
		if (p) cout << ' ';
		cout << B[p] + 1;
	}
	cout << "\n";
	return 0;
}
