// S171 TV Ratings
// Simulate each household's (on/off, channel) state through the
// chronological button records, collecting the time intervals during
// which it watches each channel. Then, per channel, sweep the interval
// endpoints to get the viewer count over time and integrate it over the
// channel's programmes. Output total viewer-seconds / duration per
// programme.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, L;
	if (!(cin >> N >> M >> L)) return 0;
	vector<vector<int>> dur(N);
	vector<vector<int>> start(N); // programme start times, plus sentinel 86400
	for (int i = 0; i < N; i++) {
		int Ci;
		cin >> Ci;
		dur[i].resize(Ci);
		start[i].resize(Ci + 1);
		int acc = 0;
		for (int j = 0; j < Ci; j++) {
			cin >> dur[i][j];
			start[i][j] = acc;
			acc += dur[i][j];
		}
		start[i][Ci] = 86400;
	}
	vector<int> on(M), ch(M), lastT(M, 0);
	for (int i = 0; i < M; i++) {
		int p, q;
		cin >> p >> q;
		on[i] = p;
		ch[i] = q - 1;
	}
	vector<vector<pair<int,int>>> intervals(N); // per channel: [s, e)
	for (int k = 0; k < L; k++) {
		int T, H, B;
		cin >> T >> H >> B;
		int h = H - 1;
		if (on[h] && T > lastT[h]) intervals[ch[h]].push_back({lastT[h], T});
		if (B == 0) on[h] = !on[h];
		else if (on[h]) ch[h] = B - 1;
		lastT[h] = T;
	}
	for (int h = 0; h < M; h++)
		if (on[h] && lastT[h] < 86400) intervals[ch[h]].push_back({lastT[h], 86400});

	cout << fixed << setprecision(10);
	for (int i = 0; i < N; i++) {
		int Ci = (int)dur[i].size();
		vector<long long> total(Ci, 0);
		// sweep events
		vector<pair<int,int>> ev;
		ev.reserve(intervals[i].size() * 2);
		for (auto &pr : intervals[i]) {
			ev.push_back({pr.first, +1});
			ev.push_back({pr.second, -1});
		}
		sort(ev.begin(), ev.end());
		long long viewers = 0;
		int prev = 0;
		size_t e = 0;
		int prog = 0; // programme pointer for segment integration
		auto addSegment = [&](int s, int t, long long v) {
			if (v == 0 || s >= t) return;
			while (prog < Ci && start[i][prog + 1] <= s) prog++;
			int p = prog;
			int cur = s;
			while (cur < t && p < Ci) {
				int segEnd = min(t, start[i][p + 1]);
				total[p] += v * (long long)(segEnd - cur);
				cur = segEnd;
				if (cur == start[i][p + 1]) p++; // only advance on a true boundary crossing
			}
			prog = p;
		};
		while (e < ev.size()) {
			int t = ev[e].first;
			addSegment(prev, t, viewers);
			// apply all deltas at t
			while (e < ev.size() && ev[e].first == t) {
				viewers += ev[e].second;
				e++;
			}
			prev = t;
		}
		for (int j = 0; j < Ci; j++) {
			if (j) cout << ' ';
			cout << (double)total[j] / (double)dur[i][j];
		}
		cout << "\n";
	}
	return 0;
}
