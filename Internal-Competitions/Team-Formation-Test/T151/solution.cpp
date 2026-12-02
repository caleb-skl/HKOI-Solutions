// T151 Conveyor Belt Sushi
// The belt starts full: slot i holds sushi i. Alice sits at slot K.
// Each second she acts (TAKE the sushi at slot K / BLOCK the sushi at
// slot K plus the chain of sushi immediately to its right / NOTHING),
// then every unblocked sushi moves one slot left (slot 1 wraps to
// slot N) and the marks clear.
//
// Model: give each sushi a phase w = (label - 1 + delays) mod N, where
// delays counts how often it has been blocked. At time t (t seconds
// already elapsed) sushi x sits at slot ((w_x - t) mod N) + 1, so the
// sushi at slot K is the one with w = (K - 1 + t) mod N, and the
// occupied run starting at slot K is a run of consecutive w values.
// Blocking increments the w of every sushi in the run by 1 (a rotation
// of the run plus the empty cell after it). A sqrt decomposition over
// the w-circle (blocks with lazy rotation offsets and occupied
// counts) supports point query/delete (TAKE), next-empty search and
// range rotation in O(sqrt N); a fully occupied belt is a global
// offset increment.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K, Q;
	if (!(cin >> N >> K >> Q)) return 0;
	string acts, chunk;
	while ((int)acts.size() < Q && cin >> chunk) acts += chunk;
	// sqrt decomposition over stored cells [0, N)
	const int B = 350;
	int NB = (N + B - 1) / B;
	vector<vector<int>> a(NB);
	vector<int> off(NB, 0), cnt(NB, 0), len(NB, 0);
	for (int b = 0; b < NB; b++) {
		int s = b * B;
		len[b] = min(B, N - s);
		a[b].assign(len[b], 0);
		for (int j = 0; j < len[b]; j++) a[b][j] = s + j + 1; // label = slot index + 1
		cnt[b] = len[b];
	}
	long long G = 0; // global rotation: stored = (w - G) mod N
	auto getL = [&](int b, int j) -> int { return a[b][(j + off[b]) % len[b]]; };
	auto setL = [&](int b, int j, int val) {
		int p = (j + off[b]) % len[b];
		int old = a[b][p];
		if ((old == 0) != (val == 0)) cnt[b] += (val != 0) ? 1 : -1;
		a[b][p] = val;
	};
	auto getS = [&](int s) -> int { return getL(s / B, s % B); };
	auto setS = [&](int s, int val) { setL(s / B, s % B, val); };
	// distance from s (circular, stored space) to the first empty cell; -1 if none
	auto firstEmptyFrom = [&](int s) -> int {
		int b0 = s / B, j0 = s % B;
		// segments in order: (b0, j0..len), then following blocks, finally (b0, 0..j0)
		int dist = 0;
		for (int j = j0; j < len[b0]; j++, dist++) if (getL(b0, j) == 0) return dist;
		for (int step = 1; step < NB; step++) {
			int b = (b0 + step) % NB;
			if (cnt[b] == len[b]) { dist += len[b]; continue; }
			for (int j = 0; j < len[b]; j++, dist++) if (getL(b, j) == 0) return dist;
		}
		for (int j = 0; j < j0; j++, dist++) if (getL(b0, j) == 0) return dist;
		return -1;
	};
	// rotate stored arc [S, S+L] (circular, L+1 cells, last one empty) right by 1
	auto rotateArcRight = [&](int S, int L) {
		struct Seg { int b, l, r, gstart; };
		vector<Seg> segs;
		int pos = S, remaining = L + 1;
		while (remaining > 0) {
			int b = pos / B, j = pos % B;
			int take = min(len[b] - j, remaining);
			segs.push_back({b, j, j + take - 1, pos});
			pos = (pos + take) % N;
			remaining -= take;
		}
		int carry = getS((S + L) % N); // old value at arc end (0)
		for (int si = (int)segs.size() - 1; si >= 0; si--) {
			auto sg = segs[si];
			bool isFirst = (si == 0);
			int predVal = isFirst ? carry : getS((sg.gstart - 1 + N) % N);
			if (sg.l == 0 && sg.r == len[sg.b] - 1) {
				// full block: rotate via offset, then fix logical 0
				int oldLast = getL(sg.b, len[sg.b] - 1);
				off[sg.b] = (off[sg.b] - 1 + len[sg.b]) % len[sg.b];
				// after offset change logical 0 holds oldLast; overwrite with predVal
				int p = (0 + off[sg.b]) % len[sg.b];
				a[sg.b][p] = predVal;
				cnt[sg.b] += (predVal != 0 ? 1 : 0) - (oldLast != 0 ? 1 : 0);
			} else {
				for (int j = sg.r; j > sg.l; j--) setL(sg.b, j, getL(sg.b, j - 1));
				setL(sg.b, sg.l, predVal);
			}
		}
	};
	string out;
	for (int t = 0; t < Q; t++) {
		char act = acts[t];
		int wStar = (int)((K - 1 + t) % N);
		int sStar = (int)((wStar - G) % N + N) % N;
		if (act == 'T') {
			int label = getS(sStar);
			out += to_string(label == 0 ? -1 : label);
			out += '\n';
			if (label != 0) setS(sStar, 0);
		} else if (act == 'B') {
			int L = firstEmptyFrom(sStar);
			if (L == -1) G = (G + 1) % N;      // whole belt blocked: global shift
			else if (L >= 1) rotateArcRight(sStar, L);
		}
	}
	cout << out;
	return 0;
}
