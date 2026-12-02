// J264 Shy Students: construct a connected seating plan (polyomino)
// where each student's occupied-neighbour count is at most their
// shyness (1..4). A tree degree sequence is feasible iff, sorted, each
// cell degree is at most the corresponding sorted shyness. Three shape
// families are searched:
//  A) a spine path with teeth alternating sides (degrees <= 3);
//  B) a spine path with teeth only at even internal columns, up to two
//     per column (degrees <= 4);
//  C) a chain of degree-4 hubs joined by degree-2 bridges, with leaves
//     on the free arms and an optional path tail / dropped leaves.
// Necessary condition: sum of shyness >= 2(N - 1); N == 1 is trivial.
#include <bits/stdc++.h>
using namespace std;

int N1, N2, N3, N4, N;
vector<int> caps; // sorted ascending shyness values

// degree-count vector -> feasible?
bool feasible(const array<int, 5>& degCnt) {
	// build sorted degree list implicitly via cumulative counts
	vector<int> degs;
	for (int d = 0; d <= 4; d++) for (int i = 0; i < degCnt[d]; i++) degs.push_back(d);
	if ((int)degs.size() != N) return false;
	sort(degs.begin(), degs.end());
	for (int i = 0; i < N; i++) if (degs[i] > caps[i]) return false;
	return true;
}

// Assign students to cells: cells are (r, c, degree); greedily give the
// smallest sufficient shyness. Returns grid lines or empty on failure.
vector<string> buildGrid(vector<tuple<int, int, int>>& cells) {
	sort(cells.begin(), cells.end(), [](auto& a, auto& b) { return get<2>(a) < get<2>(b); });
	int capIdx = 0;
	vector<tuple<int, int, int>> placed;
	for (auto& cell : cells) {
		while (capIdx < N && caps[capIdx] < get<2>(cell)) capIdx++;
		if (capIdx >= N) return {};
		placed.push_back({get<0>(cell), get<1>(cell), caps[capIdx]});
		capIdx++;
	}
	int R = 0, C = 0;
	for (auto& p : placed) { R = max(R, get<0>(p) + 1); C = max(C, get<1>(p) + 1); }
	vector<string> g(R, string(C, '.'));
	for (auto& p : placed) g[get<0>(p)][get<1>(p)] = char('0' + get<2>(p));
	return g;
}

int degreeOf(const vector<tuple<int, int, int>>& cells, const set<pair<int, int>>& occ, int r, int c) {
	int d = 0;
	const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
	for (int k = 0; k < 4; k++) if (occ.count({r + dr[k], c + dc[k]})) d++;
	return d;
}

vector<string> finish(vector<pair<int, int>>& pos) {
	set<pair<int, int>> occ(pos.begin(), pos.end());
	vector<tuple<int, int, int>> cells;
	for (auto& p : pos) cells.push_back({p.first, p.second, degreeOf(cells, occ, p.first, p.second)});
	// shift to positive coordinates
	int minR = INT_MAX, minC = INT_MAX;
	for (auto& p : pos) { minR = min(minR, p.first); minC = min(minC, p.second); }
	vector<tuple<int, int, int>> shifted;
	for (auto& cell : cells) shifted.push_back({get<0>(cell) - minR, get<1>(cell) - minC, get<2>(cell)});
	return buildGrid(shifted);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N1 >> N2 >> N3 >> N4)) return 0;
	N = N1 + N2 + N3 + N4;
	for (int i = 0; i < N1; i++) caps.push_back(1);
	for (int i = 0; i < N2; i++) caps.push_back(2);
	for (int i = 0; i < N3; i++) caps.push_back(3);
	for (int i = 0; i < N4; i++) caps.push_back(4);
	sort(caps.begin(), caps.end());
	if (N == 1) {
		cout << "Possible\n1 1\n" << caps[0] << "\n";
		return 0;
	}
	long long sum = 0;
	for (int c : caps) sum += c;
	if (sum < 2LL * (N - 1)) { cout << "Impossible\n"; return 0; }

	// Design B': spine of length m (row 1); up teeth only at internal
	// columns of parity a, down teeth only at internal columns of parity
	// b (so same-side teeth are never adjacent and every tooth is a
	// leaf). o columns carry teeth on both sides (degree-4 spine cells).
	for (int m = 2; m <= N; m++) {
		int tau = N - m;
		if (tau < 0) continue;
		for (int a = 0; a <= 1; a++) for (int b = 0; b <= 1; b++) {
			vector<int> upCols, downCols;
			for (int c = 1; c <= m - 2; c++) {
				if (c % 2 == a) upCols.push_back(c);
				if (c % 2 == b) downCols.push_back(c);
			}
			for (int U = 0; U <= tau && U <= (int)upCols.size(); U++) {
				int D = tau - U;
				if (D < 0 || D > (int)downCols.size()) continue;
				int oMax = (a == b) ? min({U, D, (int)upCols.size() - max(U, D) + min(U, D)}) : 0;
				if (a == b) oMax = min(U, D);
				for (int o = 0; o <= oMax; o++) {
					if (a == b && U + D - o > (int)upCols.size()) continue;
					array<int, 5> dc{};
					dc[1] = tau + 2;
					dc[4] = o;
					dc[3] = (U - o) + (D - o);
					dc[2] = (m - 2) - (U + D - o);
					if (dc[2] < 0) continue;
					if (!feasible(dc)) continue;
					vector<pair<int, int>> pos;
					for (int c = 0; c < m; c++) pos.push_back({1, c});
					if (a == b) {
						int idx = 0;
						for (int i = 0; i < o; i++, idx++) { pos.push_back({0, upCols[idx]}); pos.push_back({2, upCols[idx]}); }
						for (int i = 0; i < U - o; i++, idx++) pos.push_back({0, upCols[idx]});
						for (int i = 0; i < D - o; i++, idx++) pos.push_back({2, upCols[idx]});
					} else {
						for (int i = 0; i < U; i++) pos.push_back({0, upCols[i]});
						for (int i = 0; i < D; i++) pos.push_back({2, downCols[i]});
					}
					if ((int)pos.size() != N) continue;
					auto g = finish(pos);
					if (!g.empty()) { cout << "Possible\n" << g.size() << ' ' << g[0].size() << "\n"; for (auto& row : g) cout << row << "\n"; return 0; }
				}
			}
		}
	}
	// Design C: hub chain: k hubs (degree 4) at (1, 1), (1, 3), (1, 5)...
	// joined by bridges (degree 2); leaves on free arms; the last hub may
	// drop leaves, and a path tail may extend from its outer arm.
	for (int k = 1; k <= N; k++) {
		for (int drop = 0; drop <= 3; drop++) {
			for (int tail = 0; tail <= N; tail++) {
				int leaves = 2 * k + 2 - drop + (tail > 0 ? 1 : 0);
				int total = k + max(0, k - 1) + (2 * k + 2 - drop) + tail;
				if (tail > 0) total -= 1; // outer leaf replaced by tail start (still one cell)
				if (total != N) continue;
				array<int, 5> dc{};
				dc[4] = k; dc[2] = max(0, k - 1) + max(0, tail - 1); dc[1] = leaves;
				if (tail > 0) dc[1] = 2 * k + 2 - drop - 1 + 1;
				if (!feasible(dc)) continue;
				vector<pair<int, int>> pos;
				for (int i = 0; i < k; i++) {
					int c = 1 + 2 * i;
					pos.push_back({1, c});                 // hub
					pos.push_back({0, c});                 // up leaf
					pos.push_back({2, c});                 // down leaf
					if (i + 1 < k) pos.push_back({1, c + 1}); // bridge
				}
				pos.push_back({1, 0});                     // left leaf of first hub
				// right side of last hub: leaf or tail
				int lastC = 1 + 2 * (k - 1);
				int dropped = drop;
				// drop order: right leaf first, then up/down of last hub
				if (tail > 0) {
					for (int t = 1; t <= tail; t++) pos.push_back({1, lastC + t});
				} else if (dropped == 0) {
					pos.push_back({1, lastC + 1});
				} else dropped--; // right leaf dropped
				if (dropped > 0) {
					// drop up leaf of last hub
					pos.erase(remove(pos.begin(), pos.end(), make_pair(0, lastC)), pos.end());
					dropped--;
				}
				if (dropped > 0) {
					pos.erase(remove(pos.begin(), pos.end(), make_pair(2, lastC)), pos.end());
					dropped--;
				}
				if ((int)pos.size() != N) continue;
				auto g = finish(pos);
				if (!g.empty()) { cout << "Possible\n" << g.size() << ' ' << g[0].size() << "\n"; for (auto& row : g) cout << row << "\n"; return 0; }
			}
		}
	}
	cout << "Impossible\n";
	return 0;
}
