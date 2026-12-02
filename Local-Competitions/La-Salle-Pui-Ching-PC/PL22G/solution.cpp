// PL22G - Great Plummet
// For each i, over the window A[max(1, i-M+1)..i], find the
// minimum sum of a maximal negative run intersected with
// the window (0 if there is none). Only two runs can change
// their intersected sum per step: the run containing the
// right end i (grows) and the run containing the element
// that leaves the window on the left (shrinks or expires).
// A multiset holds the current sums of all active runs.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<long long> A(N + 2, 0), pref(N + 2, 0);
	for (int i = 1; i <= N; i++) {
		cin >> A[i];
		pref[i] = pref[i - 1] + A[i];
	}
	// run id per position (-1 if A[i] >= 0), run bounds
	vector<int> runId(N + 2, -1), runL, runR;
	for (int i = 1; i <= N; ) {
		if (A[i] >= 0) { i++; continue; }
		int s = i;
		while (i <= N && A[i] < 0) i++;
		int e = i - 1;
		int id = (int)runL.size();
		runL.push_back(s);
		runR.push_back(e);
		for (int j = s; j <= e; j++) runId[j] = id;
	}
	int R = runL.size();
	vector<long long> curVal(R, 0);
	vector<char> active(R, 0);
	multiset<long long> ms;
	auto runValue = [&](int id, int l, int i) -> long long {
		int lo = max(runL[id], l);
		int hi = min(runR[id], i);
		return pref[hi] - pref[lo - 1];
	};
	auto eraseOne = [&](long long v) {
		auto it = ms.find(v);
		if (it != ms.end()) ms.erase(it);
	};
	for (int i = 1; i <= N; i++) {
		int l = max(1, i - M + 1);
		// the element i enters; the run containing i (if any) starts/extends
		if (runId[i] >= 0) {
			int id = runId[i];
			if (active[id]) eraseOne(curVal[id]);
			curVal[id] = runValue(id, l, i);
			ms.insert(curVal[id]);
			active[id] = 1;
		}
		// the element l-1 just left; update or drop its run
		if (l > 1 && runId[l - 1] >= 0) {
			int id = runId[l - 1];
			if (active[id] && id != runId[i]) {
				eraseOne(curVal[id]);
				if (runR[id] < l) {
					active[id] = 0;
				} else {
					curVal[id] = runValue(id, l, i);
					ms.insert(curVal[id]);
				}
			} else if (active[id] && id == runId[i]) {
				// same run spans the whole window edge; value already set
				if (runR[id] < l) { /* impossible: it contains i >= l */ }
			}
		}
		long long ans = ms.empty() ? 0 : *ms.begin();
		cout << ans << (i == N ? '\n' : ' ');
	}
	return 0;
}
