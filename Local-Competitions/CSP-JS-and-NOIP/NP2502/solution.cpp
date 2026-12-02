// NP2502 座位 (seat)
// Rank a_1 among all scores (descending, all distinct), then
// map the rank through the snake order: column c = (k-1)/n + 1
// fills top-to-bottom for odd c and bottom-to-top for even c.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("seat.in", "r", stdin)) return 0;
	if (!freopen("seat.out", "w", stdout)) return 0;
	int n, m;
	if (!(cin >> n >> m)) return 0;
	int total = n * m;
	vector<long long> a(total);
	for (int i = 0; i < total; i++) cin >> a[i];
	long long k = 1;
	for (int i = 1; i < total; i++) if (a[i] > a[0]) k++;
	long long c = (k - 1) / n + 1;
	long long p = (k - 1) % n;
	long long r = (c % 2 == 1) ? (p + 1) : (n - p);
	cout << c << ' ' << r << "\n";
	return 0;
}
