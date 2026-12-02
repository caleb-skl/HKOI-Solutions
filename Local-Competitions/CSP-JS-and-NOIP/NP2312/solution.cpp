// NP2312 消消樂 (game)
// Deleting adjacent equal pairs is confluent (each
// letter is its own inverse in the free product of
// Z/2's), so every string has a unique reduced form,
// computed by a stack. A substring s[l+1..r] reduces to
// empty iff the reduced forms of the prefixes of
// length l and r are equal as group elements. The
// reduced form of each prefix is a persistent stack;
// hash it (two mod primes) and count equal pairs.
#include <bits/stdc++.h>
using namespace std;
int main() {
	if (!freopen("game.in", "r", stdin)) return 0;
	if (!freopen("game.out", "w", stdout)) return 0;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	string s;
	if (!(cin >> n)) return 0;
	cin >> s;
	const long long MOD1 = 1000000007, MOD2 = 1000000009, BASE = 9113823;
	vector<int> prevv(n + 1, 0), top(n + 1, 0), depth(n + 1, 0);
	vector<int> h1(n + 1, 0), h2(n + 1, 0);
	// node i (1-indexed) = character s[i-1] pushed on the stack of prefix i-1
	for (int i = 1; i <= n; i++) {
		int c = s[i - 1] - 'a' + 1;
		prevv[i] = top[i - 1];
		h1[i] = (int)((h1[top[i - 1]] * BASE + c) % MOD1);
		h2[i] = (int)((h2[top[i - 1]] * BASE + c) % MOD2);
		depth[i] = depth[top[i - 1]] + 1;
		int t = top[i - 1];
		if (t > 0 && s[t - 1] == s[i - 1]) top[i] = prevv[t]; // pop: top node's char equals c
		else top[i] = i;
	}
	// key of prefix i = (hash of reduced form, depth) at node top[i]; empty = node 0
	vector<tuple<int, int, int>> keys;
	keys.reserve(n + 1);
	for (int i = 0; i <= n; i++) {
		int t = top[i];
		keys.push_back({h1[t], h2[t], depth[t]});
	}
	sort(keys.begin(), keys.end());
	long long ans = 0, run = 1;
	for (size_t i = 1; i < keys.size(); i++) {
		if (keys[i] == keys[i - 1]) run++;
		else { ans += run * (run - 1) / 2; run = 1; }
	}
	ans += run * (run - 1) / 2;
	cout << ans << "\n";
	return 0;
}
