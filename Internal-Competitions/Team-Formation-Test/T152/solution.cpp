// T152 Elevator
// The elevator's front-to-back order is the reverse of the global
// boarding order (each new boarder stands in front of everyone already
// inside). At a floor d, the people destined for d exit; anyone in
// front of the rearmost exiting person who is not exiting at d steps
// out and re-enters (2 extra door passes each). Boardings and exits
// cost 1 pass each, so the total is 2M + 2 * sum_d B_d, where B_d is
// the number of non-exiting people in front of the rearmost d-bound
// person when the elevator reaches d.
// Floors are swept in increasing order (exits before boardings at the
// same floor) with a Fenwick tree over boarding positions marking who
// is currently inside.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
	int n;
	vector<int> bit;
	Fenwick(int n = 0): n(n), bit(n + 1, 0) {}
	void add(int idx, int delta) { for (++idx; idx <= n; idx += idx & -idx) bit[idx] += delta; }
	int sumPrefix(int idx) const {
		int s = 0;
		for (++idx; idx > 0; idx -= idx & -idx) s += bit[idx];
		return s;
	}
	int rangeSum(int l, int r) const { return l > r ? 0 : sumPrefix(r) - sumPrefix(l - 1); }
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long H;
	if (!(cin >> N >> H)) return 0;
	map<long long, vector<int>> boardAt; // floor -> board indices boarding there
	map<long long, vector<int>> exitAt;  // floor -> board indices exiting there
	int boardCounter = 0;
	for (int i = 0; i < N; i++) {
		long long f; int c;
		cin >> f >> c;
		for (int j = 0; j < c; j++) {
			long long d; cin >> d;
			boardAt[f].push_back(boardCounter);
			exitAt[d].push_back(boardCounter);
			boardCounter++;
		}
	}
	int M = boardCounter;
	Fenwick ft(M);
	long long sumB = 0;
	// sweep floors in increasing order over the union of both maps
	auto itB = boardAt.begin();
	auto itE = exitAt.begin();
	while (itB != boardAt.end() || itE != exitAt.end()) {
		long long fl;
		if (itE == exitAt.end()) fl = itB->first;
		else if (itB == boardAt.end()) fl = itE->first;
		else fl = min(itB->first, itE->first);
		if (itE != exitAt.end() && itE->first == fl) {
			auto grp = itE->second; // board indices exiting here
			sort(grp.begin(), grp.end(), greater<int>()); // descending board index
			long long best = 0;
			for (int k = 0; k < (int)grp.size(); k++) {
				int b = grp[k];
				int frontPresent = ft.rangeSum(b + 1, M - 1);
				long long val = (long long)frontPresent - k; // k group members are in front of this one
				if (val > best) best = val;
			}
			sumB += best;
			for (int b : grp) ft.add(b, -1);
			itE++;
		}
		if (itB != boardAt.end() && itB->first == fl) {
			for (int b : itB->second) ft.add(b, 1);
			itB++;
		}
	}
	cout << 2LL * M + 2 * sumB << "\n";
	return 0;
}
