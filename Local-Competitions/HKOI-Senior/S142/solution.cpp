// S142 Gene Mutation 2
// Breaking two bonds splits the circle into two arcs; the mutation is
// possible iff each arc's gene set is a cyclically consecutive block of
// 1..N (each strand is then rearranged into its block). An arc is good
// iff its value set is a line interval (max - min = length - 1) or a
// wrapping interval ([a..N] U [1..b]); the complement of a wrapping arc
// is a line interval avoiding the values 1 and N. Hence, with
//   L = #{arcs (start in [0,N), length 1..N-1) with max-min = len-1},
//   W = #{such arcs whose values also avoid 1 and N},
// the answer is (L + W) / 2.
// Counting arcs with max - min = len - 1: for a window [l, r] put
// stored(l) = (max - min) + l; the window is good iff stored(l) = r.
// Sweeping r, the active l's split into segments of constant
// (max, min); a segment [a, b] covers stored values
// [max-min+a, max-min+b] (consecutive), so two Fenwick trees over
// segment starts/ends count segments covering r in O(log N). Segment
// merges from the right are the standard monotonic updates.
// W is the same count over the two position segments between the
// positions of values 1 and N (plain subarrays there avoid both).
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
	int n;
	vector<int> bit;
	Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
	void add(int idx, int delta) {
		for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
	}
	long long sumPrefix(long long idx) const {
		if (idx < 0) return 0;
		if (idx >= n) idx = n - 1;
		long long s = 0;
		for (int i = (int)idx + 1; i > 0; i -= i & -i) s += bit[i];
		return s;
	}
};

struct Seg { int b; int mx, mn; };
static int SZ;

static void segAdd(Fenwick &FU, Fenwick &FV, int a, const Seg &s, int delta) {
	FU.add((s.mx - s.mn) + a, delta);
	FV.add((s.mx - s.mn) + s.b, delta);
}

// One monotonic pass (max if isMax, else min) with new value v = A[r],
// applied to segments from the right; merges equal neighbours.
static void mergePass(map<int, Seg> &segs, Fenwick &FU, Fenwick &FV, int v, bool isMax) {
	if (segs.empty()) return;
	auto it = prev(segs.end());
	while (true) {
		Seg s = it->second;
		bool cond = isMax ? (s.mx <= v) : (s.mn >= v);
		if (!cond) break;
		segAdd(FU, FV, it->first, s, -1);
		if (isMax) s.mx = v; else s.mn = v;
		it->second = s;
		segAdd(FU, FV, it->first, s, +1);
		auto itR = next(it);
		if (itR != segs.end() && itR->second.mx == s.mx && itR->second.mn == s.mn) {
			Seg rgt = itR->second;
			segAdd(FU, FV, itR->first, rgt, -1);
			segAdd(FU, FV, it->first, s, -1);
			Seg merged{rgt.b, s.mx, s.mn};
			segs.erase(itR);
			it->second = merged;
			segAdd(FU, FV, it->first, merged, +1);
		}
		if (it == segs.begin()) break;
		it = prev(it);
	}
}

// Count windows [l, r] with max-min = r-l over A[0..R-1],
// starts l <= startCap, window length <= maxLen.
static long long countGood(const vector<int> &A, int R, int startCap, int maxLen) {
	map<int, Seg> segs;
	Fenwick FU(SZ), FV(SZ);
	long long total = 0;
	for (int r = 0; r < R; r++) {
		int Lbound = max(0, r - maxLen + 1);
		while (!segs.empty()) {
			auto it = segs.begin();
			if (it->second.b < Lbound) {
				segAdd(FU, FV, it->first, it->second, -1);
				segs.erase(it);
			} else if (it->first < Lbound) {
				Seg s = it->second;
				segAdd(FU, FV, it->first, s, -1);
				segs.erase(it);
				segs[Lbound] = s;
				segAdd(FU, FV, Lbound, s, +1);
				break;
			} else break;
		}
		if (r <= startCap) {
			Seg s{r, A[r], A[r]};
			segs[r] = s;
			segAdd(FU, FV, r, s, +1);
		}
		mergePass(segs, FU, FV, A[r], true);
		mergePass(segs, FU, FV, A[r], false);
		total += FU.sumPrefix(r) - FV.sumPrefix(r - 1);
	}
	return total;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> p(N);
	for (int i = 0; i < N; i++) cin >> p[i];
	SZ = 2 * N + 5;
	vector<int> A(2 * N);
	for (int i = 0; i < 2 * N; i++) A[i] = p[i % N];
	long long L = countGood(A, 2 * N - 2, N - 1, N - 1);
	int pos1 = -1, posN = -1;
	for (int i = 0; i < N; i++) {
		if (p[i] == 1) pos1 = i;
		if (p[i] == N) posN = i;
	}
	auto between = [&](int from, int to) {
		vector<int> seg;
		for (int i = (from + 1) % N; i != to; i = (i + 1) % N) seg.push_back(p[i]);
		return seg;
	};
	long long W = 0;
	for (auto seg : {between(pos1, posN), between(posN, pos1)}) {
		int M = (int)seg.size();
		if (M > 0) W += countGood(seg, M, M - 1, M);
	}
	cout << (L + W) / 2 << "\n";
	return 0;
}
