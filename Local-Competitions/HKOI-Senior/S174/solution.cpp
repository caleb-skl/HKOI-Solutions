// S174 Magic Triangle II
// Both upright and inverted triangles of side K must have equal vertex
// sums (Sample 2 forces the inverted ones: its initial grid is already
// upright-magical, yet the official answer is 3, not 0).
// If two triangles share two vertices, their third vertices are equal
// in every magical grid. The classes generated this way are exactly
// the sets of vertices (i, j) with fixed (d mod K, i mod K,
// (d + i) mod 3K), where d = i - j (verified against the pairing
// classes for all N <= 12). The three vertices of any triangle lie in
// the three classes of one (d mod K, i mod K) group whose
// (d + i) mod 3K values are s, s + K, s + 2K, so each group contributes
// a single equation x + y + z = S, and groups are coupled only through
// the common sum S. Classes in no triangle are free.
// For a class c, F_c(v) = total cost of setting all its vertices to v
// is convex piecewise linear. For each group, H_g(S) = min of
// F0(x) + F1(y) + F2(z) over x + y + z = S is an inf-convolution of
// convex functions (monotone argmin, linear sweep); the answer
// minimises sum_g H_g(S) + (free classes' minima) over S in [3, 1536].
#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 INF64 = (int64)4e18;
const int VMAX = 512;

// Inf-convolution of convex arrays F (on [lo1, hi1]) and G (on
// [lo2, hi2]): H[s] = min_x F[x] + G[s - x] for s in [lo1+lo2, hi1+hi2].
// arg[s] = the smallest optimal x. The argmin is monotone in s.
static void convMin(const vector<int64> &F, int lo1, int hi1,
                    const vector<int64> &G, int lo2, int hi2,
                    vector<int64> &H, vector<int> &arg) {
	int slo = lo1 + lo2, shi = hi1 + hi2;
	H.assign(shi + 1, INF64);
	arg.assign(shi + 1, -1);
	int x = lo1;
	for (int s = slo; s <= shi; s++) {
		int xmin = max(lo1, s - hi2);
		int xmax = min(hi1, s - lo2);
		if (x < xmin) x = xmin;
		if (x > xmax) x = xmax;
		while (x < xmax && F[x + 1] + G[s - x - 1] <= F[x] + G[s - x]) x++;
		H[s] = F[x] + G[s - x];
		arg[s] = x;
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	int64 A, B;
	int K;
	if (!(cin >> N >> A >> B >> K)) return 0;
	vector<vector<int>> a(N + 1);
	for (int i = 1; i <= N; i++) {
		a[i].assign(i + 1, 0);
		for (int j = 1; j <= i; j++) cin >> a[i][j];
	}
	// class of each vertex
	map<tuple<int,int,int>, int> classId;
	vector<vector<int>> vtxClass(N + 1);
	vector<vector<int>> members; // class -> list of a-values
	for (int i = 1; i <= N; i++) {
		vtxClass[i].assign(i + 1, -1);
		for (int j = 1; j <= i; j++) {
			int d = i - j;
			auto key = make_tuple(d % K, i % K, ((d + i) % (3 * K)) / K);
			auto it = classId.find(key);
			int cid;
			if (it == classId.end()) {
				cid = (int)members.size();
				classId[key] = cid;
				members.push_back({});
			} else cid = it->second;
			vtxClass[i][j] = cid;
			members[cid].push_back(a[i][j]);
		}
	}
	int Cnum = members.size();
	// F_c on [1, VMAX]
	vector<vector<int64>> F(Cnum, vector<int64>(VMAX + 1, 0));
	for (int c = 0; c < Cnum; c++)
		for (int v = 1; v <= VMAX; v++) {
			int64 sum = 0;
			for (int av : members[c])
				sum += (v >= av) ? A * (v - av) : B * (av - v);
			F[c][v] = sum;
		}
	// groups from triangles: key (alpha, beta) -> [class per step]
	map<pair<int,int>, array<int,3>> groups;
	vector<char> inGroup(Cnum, 0);
	auto addTri = [&](int i1, int j1, int i2, int j2, int i3, int j3) {
		int cs[3] = {vtxClass[i1][j1], vtxClass[i2][j2], vtxClass[i3][j3]};
		int d = i1 - j1;
		pair<int,int> gk = {d % K, i1 % K};
		auto &arr = groups[gk];
		if (!inGroup[cs[0]] && !inGroup[cs[1]] && !inGroup[cs[2]]) {
			arr = {-1, -1, -1};
		}
		int ij[3][2] = {{i1, j1}, {i2, j2}, {i3, j3}};
		for (int t = 0; t < 3; t++) {
			int dd = ij[t][0] - ij[t][1];
			int step = ((dd + ij[t][0]) % (3 * K)) / K;
			arr[step] = cs[t];
			inGroup[cs[t]] = 1;
		}
	};
	for (int r = 1; r + K <= N; r++) {
		for (int c = 1; c <= r; c++)
			addTri(r, c, r + K, c, r + K, c + K);
		for (int c = 1; c + K <= r; c++)
			addTri(r, c, r, c + K, r + K, c + K);
	}
	// per-group convolutions
	struct GroupInfo {
		array<int,3> cls;
		vector<int64> H;      // over S in [3, 1536]
		vector<int> arg2;     // S -> optimal (x + y)
		vector<int> arg1;     // (x + y) -> optimal x
	};
	vector<GroupInfo> ginfos;
	vector<int64> totalByS(3 * VMAX + 1, 0);
	for (auto &kv : groups) {
		GroupInfo gi;
		gi.cls = kv.second;
		vector<int64> H1;
		convMin(F[gi.cls[0]], 1, VMAX, F[gi.cls[1]], 1, VMAX, H1, gi.arg1);
		convMin(H1, 2, 2 * VMAX, F[gi.cls[2]], 1, VMAX, gi.H, gi.arg2);
		for (int S = 3; S <= 3 * VMAX; S++) totalByS[S] += gi.H[S];
		ginfos.push_back(std::move(gi));
	}
	// free classes
	vector<int> classVal(Cnum, -1);
	int64 freeCost = 0;
	for (int c = 0; c < Cnum; c++) {
		if (inGroup[c]) continue;
		int best = 1;
		for (int v = 2; v <= VMAX; v++)
			if (F[c][v] < F[c][best]) best = v;
		classVal[c] = best;
		freeCost += F[c][best];
	}
	int bestS = 3;
	for (int S = 4; S <= 3 * VMAX; S++)
		if (totalByS[S] < totalByS[bestS]) bestS = S;
	int64 answer = totalByS[bestS] + freeCost;
	for (auto &gi : ginfos) {
		int s2 = gi.arg2[bestS];
		int x = gi.arg1[s2];
		int y = s2 - x;
		int z = bestS - s2;
		classVal[gi.cls[0]] = x;
		classVal[gi.cls[1]] = y;
		classVal[gi.cls[2]] = z;
	}
	cout << answer << "\n";
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= i; j++) {
			if (j > 1) cout << ' ';
			cout << classVal[vtxClass[i][j]];
		}
		cout << "\n";
	}
	return 0;
}
