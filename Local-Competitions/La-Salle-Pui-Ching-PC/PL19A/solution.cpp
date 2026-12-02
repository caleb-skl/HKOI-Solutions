// PL19A - A Billionaire
// Buying in nondecreasing price order is optimal: if a dearer
// item is bought at day t and a cheaper one later at day t',
// swapping them keeps both affordable (the cheaper one costs
// less at day t, and by day t' the total spent is the same).
// With the order fixed, buy each item as early as possible:
// day = max(previous day + 1, first day with K + day*E >=
// price + already spent).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	long long K, E;
	if (!(cin >> N >> K >> E)) return 0;
	vector<long long> c(N);
	for (int i = 0; i < N; i++) cin >> c[i];
	sort(c.begin(), c.end());
	long long spent = 0, day = 0;
	for (int i = 0; i < N; i++) {
		long long need = c[i] + spent - K; // need day*E >= need
		long long tneed = (need <= 0) ? need : (need + E - 1) / E;
		day = max(day + 1, tneed);
		spent += c[i];
	}
	cout << day << "\n";
	return 0;
}
