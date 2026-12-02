// PL17E Expected Score
// R counts all rounds: R - 1 are described, then Hackson
// plays one final round. Let S0 be the best past score and U
// the number of unopened chests. In the final round only
// three kinds of choice can help:
//   * a fully-known pair of value v: gain max(0, v - S0);
//   * a known singleton v plus an unknown chest: the unknown
//     chest is its mate with probability 1 / U, gain
//     max(0, v - S0) / U;
//   * two unknown chests: for each value w whose two copies
//     are both unseen, the pair matches with probability
//     1 / C(U, 2), total gain sum_w max(0, w - S0) / C(U, 2).
// The answer is S0 plus the largest gain (all other choices
// score 0 in the final round and are never better).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	long long N;
	int R;
	if (!(cin >> N >> R)) return 0;
	vector<int> chestVal(2 * N + 1, 0);
	vector<int> cnt(N + 1, 0);
	long long S0 = 0;
	vector<char> opened(2 * N + 1, 0);
	for (int i = 0; i < R - 1; i++) {
		long long x, y;
		int Cx, Cy;
		cin >> x >> y >> Cx >> Cy;
		chestVal[x] = Cx; chestVal[y] = Cy;
		opened[x] = opened[y] = 1;
		if (Cx == Cy) S0 = max(S0, (long long)Cx);
	}
	long long openedCnt = 0;
	for (int i = 1; i <= 2 * N; i++) if (opened[i]) { openedCnt++; cnt[chestVal[i]]++; }
	long long U = 2 * N - openedCnt;
	long double gain = 0;
	for (long long v = 1; v <= N; v++) {
		long double f = v > S0 ? (long double)(v - S0) : 0;
		if (f == 0) continue;
		if (cnt[v] == 2) gain = max(gain, f);
		else if (cnt[v] == 1 && U >= 1) gain = max(gain, f / (long double)U);
	}
	if (U >= 2) {
		long double sum = 0;
		for (long long v = 1; v <= N; v++)
			if (cnt[v] == 0 && v > S0) sum += (long double)(v - S0);
		gain = max(gain, sum / ((long double)U * (U - 1) / 2));
	}
	cout.setf(ios::fixed); cout << setprecision(10) << (double)(S0 + gain) << "\n";
	return 0;
}
