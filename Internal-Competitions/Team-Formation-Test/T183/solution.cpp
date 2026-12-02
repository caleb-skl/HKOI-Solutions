// T183 Exam Anti-Cheat — output-only optimiser.
// Maximise the minimum same-colour Euclidean distance. Coordinates are
// integers, so squared distances are integers and the optimum squared
// distance is an integer. Method: target escalation — for a target T2,
// minimise penalty = sum over same-colour pairs with d2 < T2 of (T2 - d2)
// by simulated annealing (single-point recolouring). Penalty 0 means a
// colouring with min squared distance >= T2 exists; record it and raise
// the target. Usage: anneal examX.in examX.out seconds seed
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char **argv) {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const char *inPath = argv[1];
	const char *outPath = argv[2];
	double budget = argc > 3 ? atof(argv[3]) : 60.0;
	unsigned seed = argc > 4 ? (unsigned)atoi(argv[4]) : 12345;
	ifstream in(inPath);
	int N, V; in >> N >> V;
	vector<int> xs(N), ys(N);
	for (int i = 0; i < N; i++) in >> xs[i] >> ys[i];
	vector<int> d2((size_t)N * N);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++) {
			int dx = xs[i] - xs[j], dy = ys[i] - ys[j];
			d2[(size_t)i * N + j] = dx * dx + dy * dy;
		}
	mt19937 rng(seed);
	vector<int> col(N);
	for (int i = 0; i < N; i++) col[i] = rng() % V;
	auto minD2 = [&](const vector<int> &c) {
		int m = INT_MAX;
		for (int i = 0; i < N; i++)
			for (int j = i + 1; j < N; j++)
				if (c[i] == c[j]) m = min(m, d2[(size_t)i * N + j]);
		return m;
	};
	// penalty of colouring c for target T2, and per-point contributions
	vector<long long> contrib(N);
	auto computeContrib = [&](const vector<int> &c, int T2) {
		long long total = 0;
		for (int i = 0; i < N; i++) {
			long long s = 0;
			const int *row = &d2[(size_t)i * N];
			for (int j = 0; j < N; j++)
				if (j != i && c[j] == c[i] && row[j] < T2) s += (T2 - row[j]);
			contrib[i] = s;
			total += s;
		}
		return total; // = 2 * penalty
	};
	auto contribWith = [&](int i, int colour, const vector<int> &c, int T2) {
		long long s = 0;
		const int *row = &d2[(size_t)i * N];
		for (int j = 0; j < N; j++)
			if (j != i && c[j] == colour && row[j] < T2) s += (T2 - row[j]);
		return s;
	};
	vector<int> best = col;
	int bestD2 = minD2(col);
	auto t0 = chrono::steady_clock::now();
	auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
	int T2 = bestD2 + 1;
	long long pen = computeContrib(col, T2);
	int stallRounds = 0;
	while (elapsed() < budget) {
		// one SA epoch at target T2
		double temp0 = max(1.0, T2 * 0.02), temp1 = 0.01;
		int epochIters = 200000;
		for (int it = 0; it < epochIters && pen > 0; it++) {
			double frac = (double)it / epochIters;
			double temp = temp0 * pow(temp1 / temp0, frac);
			int i = rng() % N;
			int old = col[i];
			int nw = rng() % V;
			if (nw == old) continue;
			long long oldC = contrib[i];
			long long newC = contribWith(i, nw, col, T2);
			long long delta = 2 * (newC - oldC); // total penalty change (x2 scale)
			if (delta <= 0 || uniform_real_distribution<>(0, 1)(rng) < exp(-delta / (2.0 * temp))) {
				// apply: update contrib of affected points incrementally
				col[i] = nw;
				pen += delta;
				const int *row = &d2[(size_t)i * N];
				for (int j = 0; j < N; j++) {
					if (j == i || row[j] >= T2) continue;
					if (col[j] == old) contrib[j] -= (T2 - row[j]);
					else if (col[j] == nw) contrib[j] += (T2 - row[j]);
				}
				contrib[i] = newC;
			}
		}
		if (pen == 0) {
			int cur = minD2(col);
			if (cur > bestD2) { bestD2 = cur; best = col; }
			T2 = (int)(bestD2 * 1.08) + 1;
			if (T2 <= bestD2) T2 = bestD2 + 1;
			pen = computeContrib(col, T2);
			stallRounds = 0;
		} else {
			// failed to reach 0 at this target: perturb and retry a bit lower
			stallRounds++;
			if (stallRounds >= 3) {
				T2 = bestD2 + 1 + (bestD2 - bestD2) ; // back to just above best
				T2 = bestD2 + 1;
				col = best;
				stallRounds = 0;
			}
			// perturb: recolour some conflicted points randomly
			for (int k = 0; k < N / 20 + 1; k++) {
				int i = rng() % N;
				col[i] = rng() % V;
			}
			pen = computeContrib(col, T2);
		}
	}
	// write best
	ofstream out(outPath);
	for (int i = 0; i < N; i++) out << char('A' + best[i]);
	out << "\n";
	cout << inPath << ": N=" << N << " V=" << V << " best min dist = " << sqrt((double)bestD2)
	     << " (d2=" << bestD2 << ")\n";
	return 0;
}
