// S140 Enumeration (2014 Senior)
// The sample fixes the reading: line index i counts from the BOTTOM.
// Bottom line (i = 1) has step 1 and ends in 1; the line with index i
// has step i within the line, and its last integer is i greater than
// the first integer of the line below it.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<vector<long long>> line(N + 1); // 1 = bottom
	long long firstBelow = 0;
	for (int i = 1; i <= N; i++) {
		long long last = (i == 1) ? 1 : firstBelow + i;
		vector<long long> row(N);
		for (int j = N - 1; j >= 0; j--) row[j] = last + (long long)i * (N - 1 - j);
		line[i] = row;
		firstBelow = row[0];
	}
	for (int i = N; i >= 1; i--) {
		for (int j = 0; j < N; j++) {
			if (j) cout << ' ';
			cout << line[i][j];
		}
		cout << "\n";
	}
	return 0;
}
