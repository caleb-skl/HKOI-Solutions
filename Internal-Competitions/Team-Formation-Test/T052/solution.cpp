// T052 Protest: 7 (INPUT) + (N-1) copies at 1 each + MST over Hamming distances.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> s(N);
	for (int i = 0; i < N; i++) cin >> s[i];
	auto dist = [&](int a, int b) {
		int d = 0;
		for (int k = 0; k < 7; k++) d += (s[a][k] != s[b][k]);
		return d;
	};
	const int INF = 1e9;
	vector<int> mind(N, INF);
	vector<char> used(N, 0);
	mind[0] = 0;
	long long mst = 0;
	for (int it = 0; it < N; it++) {
		int v = -1;
		for (int i = 0; i < N; i++) if (!used[i] && (v < 0 || mind[i] < mind[v])) v = i;
		used[v] = 1;
		mst += mind[v];
		for (int i = 0; i < N; i++) if (!used[i]) mind[i] = min(mind[i], dist(v, i));
	}
	cout << (7 + (N - 1) + mst) << "\n";
	return 0;
}
