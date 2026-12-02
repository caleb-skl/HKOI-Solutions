// S011 Activities
// Maximum number of pairwise non-overlapping activities, where
// an activity ending at the same time another begins does NOT
// overlap. Greedy by earliest end time: take an activity whenever
// its start is >= the end of the last taken one. Output the count
// then the chosen activity numbers (1-based input order), one per
// line, in attendance order.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	if (!(cin >> n)) return 0;
	struct Act { long long s, e; int idx; };
	vector<Act> a(n);
	for (int i = 0; i < n; i++) {
		cin >> a[i].s >> a[i].e;
		a[i].idx = i + 1;
	}
	sort(a.begin(), a.end(), [](const Act &x, const Act &y) {
		if (x.e != y.e) return x.e < y.e;
		return x.s < y.s;
	});
	vector<int> chosen;
	long long lastEnd = LLONG_MIN;
	for (auto &ac : a) {
		if (ac.s >= lastEnd) {
			chosen.push_back(ac.idx);
			lastEnd = ac.e;
		}
	}
	cout << chosen.size() << "\n";
	for (int id : chosen) cout << id << "\n";
	return 0;
}
