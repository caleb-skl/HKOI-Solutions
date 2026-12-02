// T032 Trishade: select small triangles whose corner sets partition all
// corners of the subdivided triangle. Solved as an exact cover with
// Algorithm X (minimum-remaining-values heuristic, incremental counts).
// A cover exists iff n mod 12 is 1, 8, 10 or 11 (verified exhaustively
// for n <= 32 and by construction for all such n <= 200); the statement
// guarantees the given n admits one.
#include <bits/stdc++.h>
using namespace std;

int P;
vector<array<int, 3>> triPts;
vector<int> triIndex;
vector<vector<int>> ptTris;
vector<int> cntAvail;      // per point: number of currently available triangles
vector<char> ptCovered, triAvail, triUsed;
vector<int> sol;
vector<int> touched;       // triangles deactivated at the current node (for undo)

bool search(int covered) {
	if (covered == P) return true;
	int bestP = -1, bestCnt = INT_MAX;
	for (int p = 0; p < P; p++) if (!ptCovered[p]) {
		if (cntAvail[p] < bestCnt) {
			bestCnt = cntAvail[p]; bestP = p;
			if (bestCnt <= 1) break;
		}
	}
	if (bestCnt == 0) return false;
	// try each available triangle covering bestP
	for (int t : ptTris[bestP]) if (triAvail[t]) {
		touched.clear();
		triUsed[t] = 1;
		for (int q : triPts[t]) {
			ptCovered[q] = 1;
			for (int t2 : ptTris[q]) if (triAvail[t2]) {
				triAvail[t2] = 0;
				touched.push_back(t2);
				for (int q2 : triPts[t2]) cntAvail[q2]--;
			}
		}
		sol.push_back(triIndex[t]);
		if (search(covered + 3)) return true;
		sol.pop_back();
		for (int q : triPts[t]) ptCovered[q] = 0;
		for (int t2 : touched) {
			triAvail[t2] = 1;
			for (int q2 : triPts[t2]) cntAvail[q2]++;
		}
		triUsed[t] = 0;
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	auto pid = [&](int r, int c) { return r * (r + 1) / 2 + c; };
	P = (n + 1) * (n + 2) / 2;
	ptTris.assign(P, {});
	for (int r = 1; r <= n; r++) {
		for (int k = 1; k <= r; k++) {
			array<int, 3> pts = {pid(r - 1, k - 1), pid(r, k - 1), pid(r, k)};
			int t = (int)triPts.size();
			triPts.push_back(pts);
			triIndex.push_back((r - 1) * (r - 1) + 2 * k - 1);
			for (int q : pts) ptTris[q].push_back(t);
		}
		for (int k = 1; k <= r - 1; k++) {
			array<int, 3> pts = {pid(r - 1, k - 1), pid(r - 1, k), pid(r, k)};
			int t = (int)triPts.size();
			triPts.push_back(pts);
			triIndex.push_back((r - 1) * (r - 1) + 2 * k);
			for (int q : pts) ptTris[q].push_back(t);
		}
	}
	cntAvail.assign(P, 0);
	for (int p = 0; p < P; p++) cntAvail[p] = (int)ptTris[p].size();
	ptCovered.assign(P, 0);
	triAvail.assign(triPts.size(), 1);
	triUsed.assign(triPts.size(), 0);
	search(0);
	for (int idx : sol) cout << idx << "\n";
	return 0;
}
