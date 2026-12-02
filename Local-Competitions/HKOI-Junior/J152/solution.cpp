// J152 Royal Bodyguard: synthesise a decision list for the given
// Boolean function. At level i the surviving profiles with
// x_{p_i} = d_i are decided with label a_i, so they must be
// label-homogeneous; survivors then fix x_{p_i} = 1 - d_i and form
// a subcube. The last level must separate the remaining subcube
// by a single literal. DFS over subcubes (bitsets over the 2^N
// profiles), memoised on the partial assignment, with early
// success when the survivors are empty or label-constant (pad
// with vacuous rules and a constant-matching final literal).
#include <bits/stdc++.h>
using namespace std;

int N, SZ, W;
vector<unsigned long long> ONES;
vector<unsigned long long> LIT[16][2];
struct Rule { int p, d, a; }; // a = -1 for the final level
vector<Rule> path;
unordered_set<unsigned> failedMemo;

using Bits = vector<unsigned long long>;
Bits band(const Bits& a, const Bits& b) {
	Bits r(W);
	for (int i = 0; i < W; i++) r[i] = a[i] & b[i];
	return r;
}
long long popcnt(const Bits& a) {
	long long s = 0;
	for (auto w : a) s += __builtin_popcountll(w);
	return s;
}
bool isEmpty(const Bits& a) {
	for (auto w : a) if (w) return false;
	return true;
}
bool equalBits(const Bits& a, const Bits& b) { return a == b; }

// Append padding rules and the final literal for a state whose
// surviving profiles all have label a (or none survive).
bool finish(unsigned fixedMask, unsigned valMask, Bits R, int a) {
	vector<Rule> saved = path;
	while ((int)path.size() < N - 1) {
		if (fixedMask) {
			int p = __builtin_ctz(fixedMask) + 1;
			int c = (valMask >> (p - 1)) & 1;
			path.push_back({p, 1 - c, a});
		} else {
			// decide the x_1 = 0 half (all label a), fix x_1 = 1
			path.push_back({1, 0, a});
			fixedMask |= 1u;
			valMask |= 1u;
			R = band(R, LIT[1][1]);
		}
	}
	if ((int)path.size() == N - 1) {
		if (isEmpty(R)) {
			path.push_back({1, 0, -1});
			return true;
		}
		if (fixedMask) {
			int p = __builtin_ctz(fixedMask) + 1;
			int c = (valMask >> (p - 1)) & 1;
			int d = (a == 1 ? c : 1 - c);
			path.push_back({p, d, -1});
			return true;
		}
		path = saved;
		return false; // N == 1 constant function: impossible
	}
	return true; // path already complete (cannot happen)
}

bool dfs(unsigned fixedMask, unsigned valMask, const Bits& R, int depth) {
	long long cntR = popcnt(R);
	if (cntR == 0) return finish(fixedMask, valMask, R, 0);
	Bits rOnes = band(R, ONES);
	long long cntOnes = popcnt(rOnes);
	if (cntOnes == 0 || cntOnes == cntR) {
		if (finish(fixedMask, valMask, R, cntOnes == 0 ? 0 : 1)) return true;
	}
	if (depth == N - 1) {
		// final level: need label(x) == [x_p == d] on R
		for (int p = 1; p <= N; p++) {
			for (int d = 0; d <= 1; d++) {
				if (equalBits(band(R, LIT[p][d]), rOnes)) {
					path.push_back({p, d, -1});
					return true;
				}
			}
		}
		return false;
	}
	unsigned key = fixedMask * 65536u + valMask;
	if (failedMemo.count(key)) return false;
	struct Cand { int p, d, a; long long sz; Bits next; };
	vector<Cand> cands;
	for (int p = 1; p <= N; p++) {
		if (fixedMask & (1u << (p - 1))) continue;
		for (int d = 0; d <= 1; d++) {
			Bits matched = band(R, LIT[p][d]);
			long long m = popcnt(matched);
			if (m == 0) continue;
			long long mo = popcnt(band(matched, ONES));
			if (mo != 0 && mo != m) continue;
			cands.push_back({p, d, mo == 0 ? 0 : 1, m, band(R, LIT[p][1 - d])});
		}
	}
	sort(cands.begin(), cands.end(), [](const Cand& x, const Cand& y) { return x.sz > y.sz; });
	for (auto& cd : cands) {
		path.push_back({cd.p, cd.d, cd.a});
		unsigned nfixed = fixedMask | (1u << (cd.p - 1));
		unsigned nval = (cd.d == 0) ? (valMask | (1u << (cd.p - 1))) : (valMask & ~(1u << (cd.p - 1)));
		if (dfs(nfixed, nval, cd.next, depth + 1)) return true;
		path.pop_back();
	}
	failedMemo.insert(key);
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	SZ = 1 << N;
	W = (SZ + 63) / 64;
	ONES.assign(W, 0);
	for (int p = 1; p <= N; p++) for (int d = 0; d <= 1; d++) LIT[p][d].assign(W, 0);
	string S, lab;
	for (int i = 0; i < SZ; i++) {
		cin >> S >> lab;
		int id = 0;
		for (int p = 1; p <= N; p++) if (S[p - 1] == '1') id |= 1 << (N - p);
		if (lab == "1") ONES[id >> 6] |= 1ULL << (id & 63);
	}
	for (int id = 0; id < SZ; id++) {
		for (int p = 1; p <= N; p++) {
			int bit = (id >> (N - p)) & 1;
			LIT[p][bit][id >> 6] |= 1ULL << (id & 63);
		}
	}
	Bits R(W, ~0ULL);
	if (SZ % 64) R[W - 1] = (1ULL << (SZ % 64)) - 1;
	bool ok = dfs(0, 0, R, 0);
	if (!ok) {
		cout << "Impossible\n";
		return 0;
	}
	for (int i = 0; i < N; i++) {
		cout << path[i].p << ' ' << path[i].d;
		if (path[i].a >= 0) cout << ' ' << path[i].a;
		cout << "\n";
	}
	return 0;
}
