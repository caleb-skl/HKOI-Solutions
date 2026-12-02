// J142 Magic Stones: the set of achievable counts of bought
// stones among the current holdings is always an interval
// [lo, hi]. Buying A stones shifts both ends up by A; a gift
// changes nothing; spending A stones maps the interval to
// [max(0, lo - A), min(hi, total - A)] (each starting count b can
// end anywhere in [max(0, b - A), min(b, total - A)], and these
// intervals join up over consecutive b). A query prints hi, lo.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	long long total = 0, lo = 0, hi = 0;
	for (int i = 0; i < N; i++) {
		int T;
		cin >> T;
		if (T == 1) {
			long long A; cin >> A;
			total += A; lo += A; hi += A;
		} else if (T == 2) {
			long long A; cin >> A;
			total += A;
		} else if (T == 3) {
			long long A; cin >> A;
			lo = max(0LL, lo - A);
			hi = min(hi, total - A);
			total -= A;
		} else {
			cout << hi << ' ' << lo << "\n";
		}
	}
	return 0;
}
