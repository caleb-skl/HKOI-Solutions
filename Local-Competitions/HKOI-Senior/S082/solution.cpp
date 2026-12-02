// S082 Shy Tortoise
// In each round every adjacent '><' pair flips simultaneously (such
// pairs are disjoint). With the height function h_i = (#< among the
// first i) - (#> among the first i), a flip at pair (i, i+1) raises
// h_i by 2 and leaves the other h_j unchanged. The process ends
// exactly when h is the tent function tent_i = min(i, 2C - i),
// C = total number of '<' (the unique +-1-step mountain with the
// same endpoints), so edge i flips (tent_i - h_i)/2 times in total.
// Tortoise j turns flips_{j-1} + flips_j times (flips_0 = flips_N =
// 0) and ends facing '<' iff j <= C, else '>'.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	string s;
	cin >> s;
	ll C = 0;
	for (char ch : s) if (ch == '<') C++;
	vector<ll> flips(N + 1, 0); // flips[i] for edge i (1..N-1); 0 and N stay 0
	ll h = 0;
	for (int i = 1; i <= N - 1; i++) {
		h += (s[i - 1] == '<') ? 1 : -1; // h_i
		ll tent = min<ll>(i, 2 * C - i);
		flips[i] = (tent - h) / 2;
	}
	int Q;
	cin >> Q;
	string out;
	out.reserve(Q * 4);
	vector<ll> turns(Q);
	for (int i = 0; i < Q; i++) {
		int q;
		cin >> q;
		out += (q <= C ? '<' : '>');
		out += '\n';
		turns[i] = flips[q - 1] + flips[q];
	}
	for (int i = 0; i < Q; i++) {
		out += to_string(turns[i]);
		out += '\n';
	}
	cout << out;
	return 0;
}
