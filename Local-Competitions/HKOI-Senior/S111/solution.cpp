// S111 Nuclear Reactor
// Dir = 0: vertical separator x = a. Dir = 1: diagonal of slope +1
// through (a, 0), i.e. the line x - y = a. Particles on the line are
// absorbed. Aggregating strengths by x (resp. by d = x - y), find an
// integer a whose two side sums are equal: 2 * (sum below a) +
// (sum at a) == total.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M, Dir;
	if (!(cin >> N >> M >> Dir)) return 0;
	unordered_map<int, long long> agg;
	agg.reserve(M * 2);
	long long total = 0;
	for (int i = 0; i < M; i++) {
		int X, Y, S;
		cin >> X >> Y >> S;
		int key = (Dir == 0) ? X : X - Y;
		agg[key] += S;
		total += S;
	}
	vector<pair<int, long long>> v(agg.begin(), agg.end());
	sort(v.begin(), v.end());
	long long below = 0;
	for (size_t i = 0; i < v.size(); i++) {
		int a = v[i].first;
		long long at = v[i].second;
		// separator exactly on this key: particles there are absorbed
		if (2 * below + at == total) { cout << a << "\n"; return 0; }
		below += at;
		// separator in the gap after this key: nothing absorbed
		if (2 * below == total && i + 1 < v.size() && v[i + 1].first > a + 1) {
			cout << a + 1 << "\n";
			return 0;
		}
	}
	cout << "OH NO\n";
	return 0;
}
