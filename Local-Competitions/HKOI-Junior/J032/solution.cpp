// J032 Narrow Range Broadband: the town is a p x q grid of
// addresses; lines run along the streets, so the distance
// between a server and a client is the Manhattan distance.
// A client is served when that distance is at most r. Try
// every address for the server and output the first (in
// x-then-y order) achieving the maximum total payment, as a
// single line "x y total" (the statement allows any
// maximising address).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int p, q;
	if (!(cin >> p >> q)) return 0;
	int n, r;
	cin >> n >> r;
	struct Client { int x, y, v; };
	vector<Client> cs(n);
	for (int i = 0; i < n; i++) cin >> cs[i].x >> cs[i].y >> cs[i].v;
	long long best = -1;
	int bx = 1, by = 1;
	for (int x = 1; x <= p; x++) {
		for (int y = 1; y <= q; y++) {
			long long tot = 0;
			for (auto& c : cs)
				if (abs(c.x - x) + abs(c.y - y) <= r) tot += c.v;
			if (tot > best) {
				best = tot;
				bx = x;
				by = y;
			}
		}
	}
	cout << bx << ' ' << by << ' ' << best << "\n";
	return 0;
}
