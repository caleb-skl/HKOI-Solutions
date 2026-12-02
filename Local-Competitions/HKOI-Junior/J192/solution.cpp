// J192 Bigger, Better: choose K elements maximising
// K * median(chosen) - sum(chosen). Sort the array. For odd
// K = 2t + 1 with the median at sorted position j, the best set is
// the t smallest elements, b[j], and the t smallest elements above
// b[j]; try every j. For even K = 2t the two middle elements may be
// taken adjacent (shifting the lower middle up toward the upper one
// never decreases the gain), flanked by the t - 1 smallest elements
// below and the t - 1 smallest above the pair; try every pair.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, K;
	if (!(cin >> N >> K)) return 0;
	vector<long long> b(N);
	for (int i = 0; i < N; i++) cin >> b[i];
	sort(b.begin(), b.end());
	vector<long long> pref(N + 1, 0);
	for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + b[i];
	vector<long long> best;
	long long bestGain2 = LLONG_MIN; // twice the gain (medians can be x.5)
	if (K % 2 == 1) {
		int t = K / 2;
		for (int j = t; j + t <= N - 1; j++) {
			long long sum = pref[t] + b[j] + (pref[j + t + 1] - pref[j + 1]);
			long long gain2 = 2 * (K * b[j] - sum);
			if (gain2 > bestGain2) {
				bestGain2 = gain2;
				best.clear();
				for (int i = 0; i < t; i++) best.push_back(b[i]);
				best.push_back(b[j]);
				for (int i = j + 1; i <= j + t; i++) best.push_back(b[i]);
			}
		}
	} else {
		int t = K / 2;
		for (int j = t - 1; j + t <= N - 1; j++) {
			// middles b[j], b[j + 1]; below: t - 1 smallest; above: positions j + 2 .. j + t
			long long sum = pref[t - 1] + b[j] + b[j + 1] + (pref[j + t + 1] - pref[j + 2]);
			long long gain2 = (long long)K * (b[j] + b[j + 1]) - 2 * sum;
			if (gain2 > bestGain2) {
				bestGain2 = gain2;
				best.clear();
				for (int i = 0; i < t - 1; i++) best.push_back(b[i]);
				best.push_back(b[j]);
				best.push_back(b[j + 1]);
				for (int i = j + 2; i <= j + t; i++) best.push_back(b[i]);
			}
		}
	}
	for (size_t i = 0; i < best.size(); i++) {
		if (i) cout << ' ';
		cout << best[i];
	}
	cout << "\n";
	return 0;
}
