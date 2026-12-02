// S073 SOS
// For a target column c, level i costs the circular distance from c
// to the nearest 's' in that level; the answer is the minimum over
// c of the sum over levels. Each level's distance-to-nearest-space
// array is computed in O(M) (two sweeps around the circle) and
// accumulated into a global array.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	vector<int> total(M, 0);
	string s;
	vector<int> d(M);
	for (int i = 0; i < N; i++) {
		cin >> s;
		// distance to nearest 's' on the cycle: first space position
		int first = -1;
		for (int j = 0; j < M; j++) if (s[j] == 's') { first = j; break; }
		// forward sweep with wrap: seed with distance from the last space
		int last = first;
		for (int j = M - 1; j >= 0; j--) if (s[j] == 's') { last = j; break; }
		int dist = (first - last + M) % M; // distance back to 'last' going forward from last+1.. 
		// simpler: compute left distance by scanning from each space
		int prev = last - M; // virtual previous space before index 0
		for (int j = 0; j < M; j++) {
			if (s[j] == 's') prev = j;
			d[j] = j - prev;
		}
		int nxt = first + M; // virtual next space after the end
		for (int j = M - 1; j >= 0; j--) {
			if (s[j] == 's') nxt = j;
			d[j] = min(d[j], nxt - j);
			total[j] += d[j];
		}
		(void)dist;
	}
	int ans = INT_MAX;
	for (int j = 0; j < M; j++) ans = min(ans, total[j]);
	cout << ans << "\n";
	return 0;
}
