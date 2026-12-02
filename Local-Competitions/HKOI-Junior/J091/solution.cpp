// J091 Set Union: merge the interval representations of X and
// Y into the minimum interval representation of the union.
// Intervals that overlap or are integer-adjacent ([1,3] and
// [4,5] together form [1,5]) merge into one.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	vector<pair<long long, long long>> iv;
	int N;
	if (!(cin >> N)) return 0;
	for (int i = 0; i < N; i++) {
		long long a, b;
		cin >> a >> b;
		if (a > b) swap(a, b);
		iv.push_back({a, b});
	}
	int M;
	cin >> M;
	for (int i = 0; i < M; i++) {
		long long a, b;
		cin >> a >> b;
		if (a > b) swap(a, b);
		iv.push_back({a, b});
	}
	sort(iv.begin(), iv.end());
	vector<pair<long long, long long>> out;
	for (auto& p : iv) {
		if (!out.empty() && p.first <= out.back().second + 1)
			out.back().second = max(out.back().second, p.second);
		else
			out.push_back(p);
	}
	cout << out.size() << "\n";
	for (auto& p : out) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
