// S101 Squares Dartboard
// Type A border: max(|x|,|y|) = d, area 4d^2. Type B border:
// |x|+|y| = d, area 2d^2. A dart on ANY border scores 0; otherwise
// it scores the points of the least-area border strictly containing
// it. Per type, the least-area container has the smallest d strictly
// greater than the dart's measure, found by binary search.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<pair<int, int>> A, B; // (d, p)
	unordered_set<int> borderA, borderB;
	for (int i = 0; i < N; i++) {
		int d, p; char t;
		cin >> d >> p >> t;
		if (t == 'A') { A.push_back({d, p}); borderA.insert(d); }
		else { B.push_back({d, p}); borderB.insert(d); }
	}
	auto prep = [&](vector<pair<int, int>> &v) {
		sort(v.begin(), v.end());
		vector<pair<int, int>> u;
		for (auto &pr : v) {
			if (!u.empty() && u.back().first == pr.first) u.back().second = max(u.back().second, pr.second);
			else u.push_back(pr);
		}
		v.swap(u);
	};
	prep(A); prep(B);
	long long total = 0;
	for (int i = 0; i < M; i++) {
		int x, y;
		cin >> x >> y;
		int m1 = max(abs(x), abs(y));
		int m2 = abs(x) + abs(y);
		if (borderA.count(m1) || borderB.count(m2)) continue; // on a border: 0
		long long bestArea = -1;
		int bestP = 0;
		auto itA = upper_bound(A.begin(), A.end(), make_pair(m1, INT_MAX));
		if (itA != A.end()) { bestArea = 4LL * itA->first * itA->first; bestP = itA->second; }
		auto itB = upper_bound(B.begin(), B.end(), make_pair(m2, INT_MAX));
		if (itB != B.end()) {
			long long area = 2LL * itB->first * itB->first;
			if (bestArea < 0 || area < bestArea) { bestArea = area; bestP = itB->second; }
		}
		if (bestArea >= 0) total += bestP;
	}
	cout << total << "\n";
	return 0;
}
