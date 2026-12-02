// S172 Degradion
// A cast reduces one course currently at the maximum score by any
// positive amount. Let bmax = max(B). The course ending at bmax has
// value >= bmax at all times, so any course with A_i < bmax can never
// be a current maximum and can never be cast: those courses are frozen
// and must already appear in B with the same multiplicities. Conversely,
// if sorted dominance B_i <= A_i holds and the frozen condition holds,
// a transformation exists: freeze the low courses, match equal values
// among the rest (only the value bmax can match, since the remaining A
// values are >= bmax and the remaining B values <= bmax), and cast each
// leftover course straight to its target in decreasing-start order -
// every changing course has start >= bmax >= every target, so it is a
// current maximum when its turn comes. Each changing course needs
// exactly one cast, so this is minimal.
// Lexicographically largest minimal sequence: casts must be ordered by
// decreasing start value; assignment among leftover courses is free, so
// give the earliest (largest-start) group the smallest targets, and
// within a group list the reductions in decreasing order.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> A(N), B(N);
	for (int i = 0; i < N; i++) cin >> A[i];
	for (int i = 0; i < N; i++) cin >> B[i];
	sort(A.begin(), A.end());
	sort(B.begin(), B.end());
	for (int i = 0; i < N; i++)
		if (B[i] > A[i]) {
			cout << "Impossible\n";
			return 0;
		}
	int bmax = B[N - 1];
	// runs of A and B
	vector<pair<int,long long>> runA, runB;
	for (int i = 0; i < N; ) {
		int j = i;
		while (j < N && A[j] == A[i]) j++;
		runA.push_back({A[i], j - i});
		i = j;
	}
	for (int i = 0; i < N; ) {
		int j = i;
		while (j < N && B[j] == B[i]) j++;
		runB.push_back({B[i], j - i});
		i = j;
	}
	// frozen check + build remaining multisets as runs.
	// remA: values >= bmax with counts; remB: B minus frozen copies.
	vector<pair<int,long long>> remA, remB;
	{
		size_t ia = 0, ib = 0;
		// count of each value in B via pointer walk over runB
		auto countB = [&](int v) -> long long {
			// binary search in runB
			int lo = 0, hi = (int)runB.size() - 1;
			while (lo <= hi) {
				int mid = (lo + hi) / 2;
				if (runB[mid].first == v) return runB[mid].second;
				if (runB[mid].first < v) lo = mid + 1;
				else hi = mid - 1;
			}
			return 0;
		};
		for (auto &ra : runA) {
			int v = ra.first;
			long long ca = ra.second;
			if (v < bmax) {
				if (countB(v) < ca) {
					cout << "Impossible\n";
					return 0;
				}
			} else {
				remA.push_back({v, ca});
			}
		}
		for (auto &rb : runB) {
			int v = rb.first;
			long long cb = rb.second;
			if (v < bmax) {
				// subtract the frozen copies of v present in A
				long long ca = 0;
				int lo = 0, hi = (int)runA.size() - 1;
				while (lo <= hi) {
					int mid = (lo + hi) / 2;
					if (runA[mid].first == v) { ca = runA[mid].second; break; }
					if (runA[mid].first < v) lo = mid + 1;
					else hi = mid - 1;
				}
				cb -= ca;
			}
			if (cb > 0) remB.push_back({v, cb});
		}
	}
	// fixed pairs at value bmax (the only value both sides can share)
	{
		long long fa = 0, fb = 0;
		for (auto &p : remA) if (p.first == bmax) fa = p.second;
		for (auto &p : remB) if (p.first == bmax) fb = p.second;
		long long fix = min(fa, fb);
		for (auto &p : remA) if (p.first == bmax) p.second -= fix;
		for (auto &p : remB) if (p.first == bmax) p.second -= fix;
	}
	// materialise leftover targets ascending
	vector<int> targets;
	for (auto &p : remB)
		for (long long t = 0; t < p.second; t++) targets.push_back(p.first);
	// groups of leftover starts, descending
	long long totalChange = 0;
	for (auto &p : remA) totalChange += p.second;
	string out;
	out.reserve(64 + targets.size() * 4);
	out += to_string(totalChange);
	out += '\n';
	size_t ptr = 0;
	for (int gi = (int)remA.size() - 1; gi >= 0; gi--) {
		int s = remA[gi].first;
		long long g = remA[gi].second;
		for (long long t = 0; t < g; t++) {
			int target = targets[ptr++];
			out += to_string(s - target);
			out += '\n';
		}
	}
	cout << out;
	return 0;
}
