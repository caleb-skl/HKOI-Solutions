// S043 Forecasting
// For day i (K+1 <= i <= N) the K-day moving-average forecast is
// the mean of the previous K days' sales. The absolute error is
// |K * a_i - window_sum| / K exactly, so the MAD is the rational
// sum|K a_i - S_i| / (K (N - K)); it is computed in integers and
// rounded half-up to 2 decimal places.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	if (!(cin >> N >> K)) return 0;
	vector<long long> a(N);
	for (auto &x : a) cin >> x;
	long long window = 0;
	for (int i = 0; i < K; i++) window += a[i];
	__int128 sumErr = 0; // sum of |K a_i - S_i|
	for (int i = K; i < N; i++) {
		long long diff = (long long)K * a[i] - window;
		sumErr += diff >= 0 ? diff : -diff;
		window += a[i] - a[i - K];
	}
	if (N == K) { // no forecast days exist; the MAD is undefined - guard against div-by-zero
		cout << "0.00\n";
		return 0;
	}
	// MAD = sumErr / (K (N-K)); rounded to 2 dp, half-up:
	// rounded100 = floor(sumErr * 100 / den + 1/2)
	__int128 den = (__int128)K * (N - K);
	__int128 num = sumErr * 100;
	long long rounded100 = (long long)((2 * num + den) / (2 * den));
	cout << rounded100 / 100 << '.';
	long long frac = rounded100 % 100;
	if (frac < 10) cout << '0';
	cout << frac << "\n";
	return 0;
}
