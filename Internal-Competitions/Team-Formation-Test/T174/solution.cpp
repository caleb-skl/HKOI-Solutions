// T174 Constellation — output-only optimiser.
// Given N stars and V vertices, find a polyline (vertices integer, in
// [-50,50]^2) covering as many stars as possible. Method: greedy seeding
// (extend the path by the vertex covering the most new stars), then
// simulated annealing on the vertex sequence with incremental coverage
// counts. Usage: solve starsX.txt constX.txt seconds seed
#include <bits/stdc++.h>
using namespace std;
struct Pt { int x, y; };
int N, V, T;
vector<Pt> stars;

bool onSeg(Pt a, Pt b, Pt s) {
	long long cr = (long long)(b.x - a.x) * (s.y - a.y) - (long long)(b.y - a.y) * (s.x - a.x);
	if (cr != 0) return false;
	return s.x >= min(a.x, b.x) && s.x <= max(a.x, b.x) && s.y >= min(a.y, b.y) && s.y <= max(a.y, b.y);
}
// farthest integer point in the box on the ray from `from` through `through` (inclusive of through)
Pt extendRay(Pt from, Pt through) {
	int dx = through.x - from.x, dy = through.y - from.y;
	int g = std::gcd(abs(dx), abs(dy));
	if (g == 0) return through;
	dx /= g; dy /= g;
	Pt p = through;
	while (true) {
		Pt q{p.x + dx, p.y + dy};
		if (q.x < -50 || q.x > 50 || q.y < -50 || q.y > 50) break;
		p = q;
	}
	return p;
}

int main(int argc, char **argv) {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	const char *inPath = argv[1];
	const char *outPath = argv[2];
	double budget = argc > 3 ? atof(argv[3]) : 60.0;
	unsigned seed = argc > 4 ? (unsigned)atoi(argv[4]) : 1;
	ifstream in(inPath);
	in >> N >> V >> T;
	stars.resize(N);
	for (int i = 0; i < N; i++) in >> stars[i].x >> stars[i].y;
	mt19937 rng(seed);
	auto t0 = chrono::steady_clock::now();
	auto elapsed = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };

	vector<Pt> cur(V), best(V);
	vector<int> coverCnt(N, 0);
	int covered = 0;
	auto segDelta = [&](Pt a, Pt b, int delta, vector<int> &cnt, int &tot) {
		for (int i = 0; i < N; i++) if (onSeg(a, b, stars[i])) {
			if (delta > 0) { if (cnt[i] == 0) tot++; cnt[i]++; }
			else { cnt[i]--; if (cnt[i] == 0) tot--; }
		}
	};
	auto fullEval = [&](const vector<Pt> &P, vector<int> &cnt) {
		fill(cnt.begin(), cnt.end(), 0);
		int tot = 0;
		for (int s = 0; s + 1 < V; s++)
			for (int i = 0; i < N; i++) if (onSeg(P[s], P[s + 1], stars[i])) {
				if (cnt[i] == 0) tot++;
				cnt[i]++;
			}
		return tot;
	};
	// ---- greedy seed ----
	{
		vector<Pt> P(V);
		P[0] = stars[rng() % N];
		vector<int> cnt(N, 0);
		int tot = 0;
		for (int k = 1; k < V; k++) {
			Pt bestPt = P[k - 1];
			int bestGain = -1;
			// candidates: every star, and the ray extension through every star
			for (int i = 0; i < N; i++) {
				for (int rep = 0; rep < 2; rep++) {
					Pt cand = rep == 0 ? stars[i] : extendRay(P[k - 1], stars[i]);
					int gain = 0;
					for (int j = 0; j < N; j++) if (cnt[j] == 0 && onSeg(P[k - 1], cand, stars[j])) gain++;
					if (gain > bestGain) { bestGain = gain; bestPt = cand; }
				}
			}
			P[k] = bestPt;
			for (int j = 0; j < N; j++) if (onSeg(P[k - 1], P[k], stars[j])) cnt[j]++;
		}
		cur = P;
		covered = fullEval(cur, coverCnt);
		best = cur;
	}
	int bestCovered = covered;
	// ---- simulated annealing ----
	vector<int> trialCnt = coverCnt;
	long long iter = 0;
	while (elapsed() < budget && bestCovered < N) {
		double frac = elapsed() / budget;
		double temp = 2.5 * (1.0 - frac) + 0.02;
		int k = rng() % V;
		Pt old = cur[k];
		Pt nw;
		int mode = rng() % 10;
		if (mode < 4) nw = stars[rng() % N];
		else if (mode < 7) {
			// point on the line through two random stars, extended to the box
			Pt a = stars[rng() % N], b = stars[rng() % N];
			nw = (rng() % 2) ? extendRay(a, b) : extendRay(b, a);
			if (rng() % 3 == 0) nw = (rng() % 2) ? a : b;
		} else if (mode < 9) {
			nw = old;
			nw.x = max(-50, min(50, nw.x + (int)(rng() % 21) - 10));
			nw.y = max(-50, min(50, nw.y + (int)(rng() % 21) - 10));
		} else {
			nw = {(int)(rng() % 101) - 50, (int)(rng() % 101) - 50};
		}
		// delta: segments k-1 and k
		trialCnt = coverCnt;
		int tot = covered;
		if (k > 0) segDelta(cur[k - 1], old, -1, trialCnt, tot);
		if (k + 1 < V) segDelta(old, cur[k + 1], -1, trialCnt, tot);
		if (k > 0) segDelta(cur[k - 1], nw, +1, trialCnt, tot);
		if (k + 1 < V) segDelta(nw, cur[k + 1], +1, trialCnt, tot);
		int delta = tot - covered;
		if (delta >= 0 || uniform_real_distribution<>(0, 1)(rng) < exp(delta / temp)) {
			cur[k] = nw;
			coverCnt = trialCnt;
			covered = tot;
			if (covered > bestCovered) { bestCovered = covered; best = cur; }
		}
		iter++;
		if (iter % 200000 == 0 && covered < bestCovered - 4) {
			// restart from best with a perturbation
			cur = best;
			for (int q = 0; q < 3; q++) cur[rng() % V] = stars[rng() % N];
			covered = fullEval(cur, coverCnt);
		}
	}
	ofstream out(outPath);
	for (auto &p : best) out << p.x << ' ' << p.y << "\n";
	cout << inPath << ": covered " << bestCovered << " / " << N << " (T=" << T << ", V=" << V << ")\n";
	return 0;
}
