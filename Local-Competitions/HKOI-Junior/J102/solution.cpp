// J102 Quest for Polar Bear: Green travels south (decreasing Y)
// from (X0, Y0). Roads are horizontal segments at heights Yi,
// disjoint from one another, given sorted by Yi. Process the
// levels below Y0 in decreasing Yi: at each level at most one
// road can contain his current X (the roads at one level are
// disjoint); if one does, he follows it to its end point X2,
// which becomes his new X, and the visit counts.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long Y0, X0;
	int N;
	if (!(cin >> Y0 >> X0 >> N)) return 0;
	struct Road { long long y, x1, x2; };
	vector<Road> roads(N);
	for (int i = 0; i < N; i++) cin >> roads[i].y >> roads[i].x1 >> roads[i].x2;
	long long X = X0;
	long long ans = 0;
	int i = N - 1;
	while (i >= 0) {
		if (roads[i].y >= Y0) { i--; continue; }
		int j = i;
		while (j >= 0 && roads[j].y == roads[i].y) j--;
		// roads (j+1 .. i) share this level, sorted by X1 then X2
		// binary search for the interval containing X
		int lo = j + 1, hi = i, found = -1;
		while (lo <= hi) {
			int mid = (lo + hi) / 2;
			long long a = min(roads[mid].x1, roads[mid].x2);
			long long b = max(roads[mid].x1, roads[mid].x2);
			if (X < a) hi = mid - 1;
			else if (X > b) lo = mid + 1;
			else { found = mid; break; }
		}
		if (found >= 0) {
			ans++;
			X = roads[found].x2;
		}
		i = j;
	}
	cout << ans << "\n";
	return 0;
}
