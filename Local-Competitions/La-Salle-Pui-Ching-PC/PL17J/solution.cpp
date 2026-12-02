// PL17J Juicy Candies
// F(b, r, s, forbid) = number of valid strings (no two
// adjacent equal) using b B's, r R's, s S's whose first
// letter != forbid, capped at 1e18. Filled by increasing
// b + r + s. Then construct the K-th string greedily:
// at each position try B, R, S in order, subtracting the
// counts of the blocks skipped.
#include <bits/stdc++.h>
using namespace std;
const unsigned long long LIM = 1000000000000000000ULL; // 1e18

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int B, R, S;
	unsigned long long K;
	if (!(cin >> B >> R >> S >> K)) return 0;
	int nb = B + 1, nr = R + 1, ns = S + 1;
	// dp[((b * nr + r) * ns + s) * 3 + forbid]
	vector<unsigned long long> dp((size_t)nb * nr * ns * 3, 0);
	auto idx = [&](int b, int r, int s, int f) -> size_t {
		return (((size_t)b * nr + r) * ns + s) * 3 + f;
	};
	for (int f = 0; f < 3; f++) dp[idx(0, 0, 0, f)] = 1;
	const int dc[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
	for (int t = 1; t <= B + R + S; t++) {
		for (int b = 0; b <= B; b++) {
			for (int r = 0; r <= R; r++) {
				int s = t - b - r;
				if (s < 0 || s > S) continue;
				int cnt[3] = {b, r, s};
				for (int f = 0; f < 3; f++) {
					unsigned long long sum = 0;
					for (int c = 0; c < 3; c++) {
						if (c == f || cnt[c] == 0) continue;
						unsigned long long v = dp[idx(b - dc[c][0], r - dc[c][1], s - dc[c][2], c)];
						sum = min(LIM, sum + v);
					}
					dp[idx(b, r, s, f)] = sum;
				}
			}
		}
	}
	int cnt[3] = {B, R, S};
	int prev = 3; // no previous letter
	string out;
	for (int pos = 0; pos < B + R + S; pos++) {
		bool placed = false;
		for (int c = 0; c < 3; c++) {
			if (c == prev || cnt[c] == 0) continue;
			unsigned long long block = dp[idx(cnt[0] - dc[c][0], cnt[1] - dc[c][1], cnt[2] - dc[c][2], c)];
			if (K > block) {
				K -= block;
			} else {
				out.push_back("BRS"[c]);
				cnt[c]--;
				prev = c;
				placed = true;
				break;
			}
		}
		if (!placed) {
			cout << "None\n";
			return 0;
		}
	}
	cout << out << "\n";
	return 0;
}
