// S044 Set Intersection
// The intersection of two unions of intervals: merge each side's
// intervals into a disjoint union, then intersect the two unions
// with a two-pointer sweep and merge the resulting pieces.
// NOTE: the statement's sample omits the piece [9,9] (from
// [9,10] n [7,9]) and thereby contradicts the statement's own
// definition and worked example; see README.md. This implements
// the defined set intersection.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
static vector<pair<ll, ll>> mergeUnion(vector<pair<ll, ll>> v) {
	sort(v.begin(), v.end());
	vector<pair<ll, ll>> out;
	for (auto &p : v) {
		if (!out.empty() && p.first <= out.back().second + 1) // overlapping or integer-adjacent: same integer set piece
			out.back().second = max(out.back().second, p.second);
		else out.push_back(p);
	}
	return out;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int N, M;
		cin >> N >> M;
		vector<pair<ll, ll>> A(N), B(M);
		for (auto &p : A) cin >> p.first >> p.second;
		for (auto &p : B) cin >> p.first >> p.second;
		A = mergeUnion(A);
		B = mergeUnion(B);
		vector<pair<ll, ll>> res;
		size_t i = 0, j = 0;
		while (i < A.size() && j < B.size()) {
			ll lo = max(A[i].first, B[j].first);
			ll hi = min(A[i].second, B[j].second);
			if (lo <= hi) res.push_back({lo, hi});
			if (A[i].second < B[j].second) i++;
			else j++;
		}
		cout << res.size() << "\n";
		for (auto &p : res) cout << p.first << ' ' << p.second << "\n";
	}
	return 0;
}
