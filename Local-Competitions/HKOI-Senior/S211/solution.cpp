// S211 Skyscraperhenge
// The drone repeats command string S forever. Track the integer height
// parameter h (actual height h + 0.5). A D step in zone x crashes (TOP)
// iff the new h satisfies h < A_x; an N step entering zone x crashes
// (SIDE) iff h < A_x.
// Let d = #D in S, m = #N in S. In cycle c (0-based) the drone starts at
// zone s_c = (c*m) mod N with height H - c*d. For step j define
//   U_j = zone offset of the checked zone from the cycle's start zone,
//   W_j = total D-count at the moment of the check (within the cycle).
// (D step: U = #N before it, W = #D before it + 1. N step: U = #N before
// it + 1, W = #D before it.) The cycle crashes iff
//   M(s_c) := max_j (W_j + A[(s_c + U_j) mod N]) > H - c*d.
// Steps sharing the same W_j = w have U_j forming one contiguous interval,
// so M(s) = max over w of (w + range-max of A over that interval, mod N),
// answered in O(1) per level with a sparse table over the doubled array.
// Start zones repeat with period L = N / gcd(N, m); for each residue
// r = 0..L-1 the first crashing cycle is computed arithmetically, and the
// minimum over residues (scanned in increasing r, stopping once r passes
// the best cycle found) gives the crash cycle. That one cycle is then
// simulated step by step to report TOP/SIDE and the zone.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long H;
	if (!(cin >> N >> H)) return 0;
	vector<long long> A(N);
	long long maxA = 0;
	for (int i = 0; i < N; i++) { cin >> A[i]; maxA = max(maxA, A[i]); }
	int K;
	string S;
	cin >> K >> S;
	long long d = 0, m = 0;
	for (char ch : S) (ch == 'D' ? d : m)++;

	if (d == 0) {
		// Only N commands: height never changes.
		for (int step = 1; step <= N; step++) {
			int z = step % N;
			if (H < A[z]) {
				cout << "SIDE\n" << z << "\n";
				return 0;
			}
		}
		cout << "FOREVER\n";
		return 0;
	}
	if (m == 0) {
		// Only D commands in zone 0: always crashes on top of building 0.
		cout << "TOP\n0\n";
		return 0;
	}

	// Per-step U_j, W_j and level intervals [Umin[w], Umax[w]].
	vector<long long> Umin(d + 1, LLONG_MAX), Umax(d + 1, LLONG_MIN);
	{
		long long prefN = 0, prefD = 0;
		for (int j = 0; j < K; j++) {
			long long U, W;
			if (S[j] == 'D') { U = prefN; W = prefD + 1; prefD++; }
			else { U = prefN + 1; W = prefD; prefN++; }
			Umin[W] = min(Umin[W], U);
			Umax[W] = max(Umax[W], U);
		}
	}
	struct Level { long long w, lo, hi; };
	vector<Level> levels;
	for (long long w = 0; w <= d; w++)
		if (Umin[w] != LLONG_MAX) levels.push_back({w, Umin[w], Umax[w]});

	// Sparse table for RMQ max over A2 = A ++ A.
	int N2 = 2 * N;
	vector<long long> A2(N2);
	for (int i = 0; i < N2; i++) A2[i] = A[i % N];
	int LOG = 1;
	while ((1 << LOG) <= N2) LOG++;
	vector<vector<long long>> st(LOG, vector<long long>(N2));
	st[0] = A2;
	for (int k = 1; k < LOG; k++)
		for (int i = 0; i + (1 << k) <= N2; i++)
			st[k][i] = max(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
	vector<int> lg(N2 + 1);
	lg[1] = 0;
	for (int i = 2; i <= N2; i++) lg[i] = lg[i / 2] + 1;
	auto rangeMax = [&](int l, int r) -> long long { // inclusive
		int k = lg[r - l + 1];
		return max(st[k][l], st[k][r - (1 << k) + 1]);
	};
	// max of A[(s + u) mod N] for u in [a, b]
	auto rangeMaxMod = [&](long long s, long long a, long long b) -> long long {
		if (b - a >= N) return maxA;
		int start = (int)((s + a) % N);
		int len = (int)(b - a);
		return rangeMax(start, start + len);
	};
	auto Mof = [&](long long s) -> long long {
		long long best = LLONG_MIN;
		for (auto &lv : levels) {
			long long cand = lv.w + rangeMaxMod(s, lv.lo, lv.hi);
			if (cand > best) best = cand;
		}
		return best;
	};

	long long g = std::gcd((long long)N, m);
	long long L = N / g; // period of start zones, in cycles
	long long bestC = LLONG_MAX;
	long long bestS = 0;
	for (long long r = 0; r < L && r <= bestC; r++) {
		long long s = (r * m) % N;
		long long Ms = Mof(s);
		long long need = H - Ms; // crash iff c*d > need
		long long c;
		if (r * d > need) c = r;
		else {
			long long rem = need - r * d; // >= 0; need c = r + L*t with L*t*d > rem
			long long t = rem / (L * d) + 1;
			c = r + L * t;
		}
		if (c < bestC) { bestC = c; bestS = s; }
	}
	// Simulate the crash cycle step by step.
	long long zone = bestS;
	long long h = H - bestC * d;
	for (int j = 0; j < K; j++) {
		if (S[j] == 'D') {
			h--;
			if (h < A[zone]) {
				cout << "TOP\n" << zone << "\n";
				return 0;
			}
		} else {
			zone = (zone + 1) % N;
			if (h < A[zone]) {
				cout << "SIDE\n" << zone << "\n";
				return 0;
			}
		}
	}
	// Unreachable: the arithmetic guarantees a crash inside this cycle.
	cout << "FOREVER\n";
	return 0;
}
