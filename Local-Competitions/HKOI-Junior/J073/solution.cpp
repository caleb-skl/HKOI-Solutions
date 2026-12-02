// J073 Shuttle Bus: passengers travel the forward arc from
// their origin to their destination on the circular route,
// possibly across round-trip boundaries, waiting at the origin
// for space. On segment s the total number of passengers whose
// arc uses it, D_s, must be spread over the M round trips with
// at most C per trip, so M >= ceil(D_s / C) for every s; the
// bound is attainable (the interval structure of the arcs makes
// the per-segment bounds sufficient), so the answer is the
// maximum of ceil(D_s / C) over all segments.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long C;
	if (!(cin >> N >> C)) return 0;
	vector<long long> diff(2 * N + 1, 0);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			long long w;
			cin >> w;
			if (w == 0 || i == j) continue;
			int d = (j - i + N) % N; // forward distance, 1..N-1
			// arc covers doubled-line positions i .. i+d-1
			diff[i] += w;
			diff[i + d] -= w;
		}
	}
	vector<long long> run(2 * N + 1, 0);
	long long cur = 0;
	for (int p = 0; p < 2 * N; p++) {
		cur += diff[p];
		run[p] = cur;
	}
	long long ans = 0;
	for (int s = 0; s < N; s++) {
		long long D = run[s] + run[s + N];
		ans = max(ans, (D + C - 1) / C);
	}
	cout << ans << "\n";
	return 0;
}
