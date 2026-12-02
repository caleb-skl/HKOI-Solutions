// T132 A Game with Laura
// Given a[0..n-1] and a permutation p[0..4] of {1..5}, find a
// subsequence of exactly 5 elements whose values are ordered
// exactly as p prescribes (a[ki] < a[kj] iff p_i < p_j), or -1.
// Pivot on the positions j2, j4 of the rank-2 and rank-4 elements
// (a[j2] < a[j4]). The remaining three elements then have pairwise
// disjoint value ranges -- rank 1 below a[j2], rank 3 strictly
// between, rank 5 above a[j4] -- so they are independent given the
// pivots: placing them in slot order, each is a single "first
// position in a window with value in an interval" query, answered
// by a merge sort tree. Trying all O(n^2) pivot pairs gives an
// O(n^2 log^2 n) algorithm.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> a;
vector<vector<long long>> seg;

void segBuild(int node, int l, int r) {
	if (l == r) { seg[node] = {a[l]}; return; }
	int mid = (l + r) / 2;
	segBuild(node * 2, l, mid);
	segBuild(node * 2 + 1, mid + 1, r);
	auto& L = seg[node * 2];
	auto& R = seg[node * 2 + 1];
	seg[node].resize(L.size() + R.size());
	merge(L.begin(), L.end(), R.begin(), R.end(), seg[node].begin());
}
static bool segHas(int node, int l, int r, int ql, int qr, long long lo, long long hi) {
	if (qr < l || r < ql) return false;
	if (ql <= l && r <= qr) {
		auto it = upper_bound(seg[node].begin(), seg[node].end(), lo);
		return it != seg[node].end() && *it < hi;
	}
	int mid = (l + r) / 2;
	return segHas(node * 2, l, mid, ql, qr, lo, hi) || segHas(node * 2 + 1, mid + 1, r, ql, qr, lo, hi);
}
// smallest index in [ql, qr] with lo < a[idx] < hi, or -1
static int firstPos(int ql, int qr, long long lo, long long hi) {
	if (ql > qr) return -1;
	if (!segHas(1, 0, n - 1, ql, qr, lo, hi)) return -1;
	int node = 1, l = 0, r = n - 1;
	while (l != r) {
		int mid = (l + r) / 2;
		bool left = ql <= mid && segHas(node * 2, l, mid, ql, min(qr, mid), lo, hi);
		if (left) { node = node * 2; r = mid; }
		else { node = node * 2 + 1; l = mid + 1; }
	}
	return l;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> n)) return 0;
	a.resize(n);
	for (int i = 0; i < n; i++) cin >> a[i];
	int p[5];
	for (int i = 0; i < 5; i++) cin >> p[i];
	int slotOfRank[6];
	for (int s = 0; s < 5; s++) slotOfRank[p[s]] = s;
	int s2 = slotOfRank[2], s4 = slotOfRank[4];
	seg.assign(4 * n + 4, {});
	segBuild(1, 0, n - 1);
	const long long NEG = (long long)-4e18, POS = (long long)4e18;
	for (int j2 = 0; j2 < n; j2++) {
		for (int j4 = 0; j4 < n; j4++) {
			if (j2 == j4 || !(a[j2] < a[j4])) continue;
			if ((s2 < s4) != (j2 < j4)) continue; // slot order must match position order
			int ansPos[5];
			ansPos[s2] = j2; ansPos[s4] = j4;
			int prevPos = -1;
			bool ok = true;
			for (int s = 0; s < 5 && ok; s++) {
				if (s == s2 || s == s4) {
					int jp = (s == s2) ? j2 : j4;
					if (jp <= prevPos) { ok = false; break; }
					prevPos = jp;
					continue;
				}
				int r = p[s];
				long long lo = (r == 1) ? NEG : (r == 3 ? a[j2] : a[j4]);
				long long hi = (r == 1) ? a[j2] : (r == 3 ? a[j4] : POS);
				int nextFixed = n - 1;
				if (s2 > s) nextFixed = min(nextFixed, j2 - 1);
				if (s4 > s) nextFixed = min(nextFixed, j4 - 1);
				int fp = firstPos(prevPos + 1, nextFixed, lo, hi);
				if (fp < 0) { ok = false; break; }
				ansPos[s] = fp;
				prevPos = fp;
			}
			if (ok) {
				for (int s = 0; s < 5; s++) {
					if (s) cout << ' ';
					cout << a[ansPos[s]];
				}
				cout << '\n';
				return 0;
			}
		}
	}
	cout << -1 << '\n';
	return 0;
}
