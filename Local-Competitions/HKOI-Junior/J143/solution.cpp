// J143 Power Socket: count placements of the plug shape
// (upright cells (0,0), (1,0), (3,0), (4,0), (2,2), (2,3)) in all
// four rotations among the given holes. Holes are stored in a
// hash set; each hole is tried as the anchor for each cell of
// each rotation and the remaining cells are looked up.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long W, H;
	int N;
	if (!(cin >> W >> H >> N)) return 0;
	unordered_set<long long> holes;
	holes.reserve(N * 2);
	vector<pair<int, int>> pts(N);
	for (int i = 0; i < N; i++) {
		int x, y;
		cin >> x >> y;
		pts[i] = {x, y};
		holes.insert(((long long)x << 32) | (unsigned int)y);
	}
	// the four rotations of the plug, cells relative to an origin
	vector<pair<int, int>> base = {{0,0},{1,0},{3,0},{4,0},{2,2},{2,3}};
	vector<vector<pair<int, int>>> rots;
	auto norm = [&](vector<pair<int, int>> v) {
		int mx = INT_MAX, my = INT_MAX;
		for (auto& p : v) { mx = min(mx, p.first); my = min(my, p.second); }
		for (auto& p : v) { p.first -= mx; p.second -= my; }
		sort(v.begin(), v.end());
		return v;
	};
	vector<pair<int, int>> cur = base;
	for (int r = 0; r < 4; r++) {
		rots.push_back(norm(cur));
		vector<pair<int, int>> nxt;
		for (auto& p : cur) nxt.push_back({p.second, -p.first});
		cur = nxt;
	}
	sort(rots.begin(), rots.end());
	rots.erase(unique(rots.begin(), rots.end()), rots.end());
	long long ans = 0;
	for (auto& shape : rots) {
		for (auto& anchorCell : shape) {
			for (auto& hp : pts) {
				int ox = hp.first - anchorCell.first;
				int oy = hp.second - anchorCell.second;
				bool ok = true;
				for (auto& c : shape) {
					long long key = ((long long)(ox + c.first) << 32) | (unsigned int)(oy + c.second);
					if (!holes.count(key)) { ok = false; break; }
				}
				if (ok) ans++;
			}
		}
	}
	// each placement is counted once per its cells (6 times)
	cout << ans / 6 << "\n";
	return 0;
}
