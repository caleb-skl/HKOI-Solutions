// T053 Shuffle: a is the arrangement after one shuffle of (1..N), i.e.
// one shuffle maps (x_1..x_N) to (x_{a_1}, ..., x_{a_N}). The number of
// shuffles to return to the original arrangement is the order of the
// permutation i -> a_i: the lcm of its cycle lengths.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> a(N + 1);
	for (int i = 1; i <= N; i++) cin >> a[i];
	vector<char> vis(N + 1, 0);
	long long ans = 1;
	for (int i = 1; i <= N; i++) if (!vis[i]) {
		long long len = 0;
		for (int x = i; !vis[x]; x = a[x]) { vis[x] = 1; len++; }
		ans = ans / std::gcd(ans, len) * len;
	}
	cout << ans << "\n";
	return 0;
}
