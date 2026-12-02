// J262 Bowling Score Recovery: only throws with at least one pin were
// recorded; zero-pin throws may be inserted freely. Frames: a first
// ball of 10 is a strike (30 points, frame ends); otherwise a second
// ball follows with the frame total at most 10, scoring 10 + first
// ball for a spare and the total for an open frame. Maximise the score.
// DP backwards: start[i] = best score for the suffix from ball i at a
// frame boundary; mid[i][a] = best score when the current frame's first
// ball was a and ball i is next. The degenerate (0, 0) frame is never
// useful and is excluded.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> A(N);
	for (int i = 0; i < N; i++) cin >> A[i];
	const long long NEG = -4e18;
	vector<long long> start(N + 1, 0), midNext(10), midCur(10);
	for (int a = 0; a < 10; a++) midNext[a] = a; // mid[N][a]: finish the frame with an inserted 0
	for (int i = N - 1; i >= 0; i--) {
		// mid[i][0]: place ball i as second ball after an inserted 0
		midCur[0] = (A[i] == 10 ? 10 : A[i]) + start[i + 1];
		long long best = midCur[0];
		if (A[i] == 10) best = max(best, 30 + start[i + 1]);       // strike
		else best = max(best, midNext[A[i]]);                     // ball i as first ball
		start[i] = best;
		for (int a = 1; a < 10; a++) {
			long long v = a + start[i]; // insert a 0 as the second ball
			if (a + A[i] <= 10) {
				long long fs = (a + A[i] == 10) ? (10 + a) : (a + A[i]);
				v = max(v, fs + start[i + 1]);
			}
			midCur[a] = v;
		}
		midNext = midCur;
	}
	cout << start[0] << "\n";
	return 0;
}
