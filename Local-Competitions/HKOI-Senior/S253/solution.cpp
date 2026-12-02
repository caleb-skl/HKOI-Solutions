// S253 Miles Away
// Reformulation. Let A be the set of session starts s (Byteland time) whose
// K-block window avoids Alice's events: one interval of starts per free arc
// of length >= K. For a start u in local time let g(u) be the number of my
// events meeting [u, u+K-1]; g is a fixed step function (coverage count of
// the intervals [L_e-K+1, R_e]). With G = {u : g(u) <= T}, query D is good
// iff (A - D) meets G, i.e. iff D lies in the difference set A - G. That
// set is a union of intervals (one dilation per pair), merged once; each
// query is then a binary search.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	ll N, K;
	if (!(cin >> N >> K)) return 0;
	int MA, MB;
	cin >> MA >> MB;
	vector<pair<ll, ll>> alice(MA), mine(MB);
	for (auto& e : alice) cin >> e.first >> e.second;
	for (auto& e : mine) cin >> e.first >> e.second;
	ll T;
	cin >> T;
	int Q;
	cin >> Q;
	vector<ll> D(Q);
	for (auto& d : D) cin >> d;
	string ans(Q, '0');
	if (K == 0) { // empty session always fits
		cout << string(Q, '1') << "\n";
		return 0;
	}
	// ---- A: start intervals from Alice's free arcs ----
	vector<pair<ll, ll>> A; // (start in [0,N), length)
	{
		vector<pair<ll, ll>> iv; // [s, e], s in [0, N)
		for (auto& e : alice) {
			ll len = (e.second - e.first + N) % N + 1;
			iv.push_back({e.first, e.first + len - 1});
		}
		sort(iv.begin(), iv.end());
		vector<pair<ll, ll>> mg;
		for (auto& p : iv) {
			if (!mg.empty() && p.first <= mg.back().second + 1)
				mg.back().second = max(mg.back().second, p.second);
			else mg.push_back(p);
		}
		// cyclic wrap merge: last interval may cover the first ones
		while (mg.size() > 1 && mg.front().first + N <= mg.back().second + 1) {
			mg.back().second = max(mg.back().second, mg.front().second + N);
			mg.erase(mg.begin());
		}
		if (mg.size() == 1 && mg[0].second - mg[0].first + 1 >= N) {
			// Alice covers everything: no free arc (A stays empty)
		} else {
			int t = mg.size();
			for (int i = 0; i < t; i++) {
				ll curE = mg[i].second;
				ll nxtS = mg[(i + 1) % t].first + (i + 1 == t ? N : 0);
				ll arcLen = nxtS - curE - 1;
				if (arcLen >= K) {
					ll a = (curE + 1) % N;
					A.push_back({a, arcLen - K + 1});
				}
			}
		}
	}
	// ---- G: {u in [0,N) : g(u) <= T} as merged intervals ----
	vector<pair<ll, ll>> G;
	{
		vector<pair<ll, ll>> ev; // (pos, delta)
		ll base = 0;
		for (auto& e : mine) {
			ll lenE = (e.second - e.first + N) % N + 1;
			ll lenI = lenE + K - 1;
			if (lenI >= N) { base++; continue; }
			ll s0 = ((e.first - K + 1) % N + N) % N;
			ll e0 = s0 + lenI - 1;
			ev.push_back({s0, +1});
			if (e0 < N) {
				ev.push_back({e0 + 1, -1});
			} else {
				ev.push_back({0, +1});
				if (e0 - N + 1 < N) ev.push_back({e0 - N + 1, -1});
			}
		}
		sort(ev.begin(), ev.end());
		ll cur = base;
		size_t i = 0;
		ll prev = 0;
		auto addSeg = [&](ll l, ll r, ll g) {
			if (l > r || g > T) return;
			if (!G.empty() && G.back().second + 1 >= l) G.back().second = r;
			else G.push_back({l, r});
		};
		while (i < ev.size()) {
			ll x = ev[i].first;
			if (x > N) break;
			if (x > prev) addSeg(prev, min(x, N) - 1, cur);
			while (i < ev.size() && ev[i].first == x) { cur += ev[i].second; i++; }
			prev = x;
		}
		if (prev < N) addSeg(prev, N - 1, cur);
	}
	if (!A.empty() && !G.empty()) {
		// ---- difference set Delta = A - G (mod N) ----
		vector<pair<ll, ll>> pieces;
		bool all = false;
		for (auto& a : A) {
			for (auto& g : G) {
				ll lenG = g.second - g.first + 1;
				ll lenD = a.second + lenG - 1;
				if (lenD >= N) { all = true; break; }
				ll x = a.first - g.second; // start
				ll y = x + lenD - 1;       // end
				while (x < 0) { x += N; y += N; }
				if (y >= N) {
					pieces.push_back({x, N - 1});
					pieces.push_back({0, y - N});
				} else pieces.push_back({x, y});
			}
			if (all) break;
		}
		if (all) {
			cout << string(Q, '1') << "\n";
			return 0;
		}
		sort(pieces.begin(), pieces.end());
		vector<pair<ll, ll>> mg;
		for (auto& p : pieces) {
			if (!mg.empty() && p.first <= mg.back().second + 1)
				mg.back().second = max(mg.back().second, p.second);
			else mg.push_back(p);
		}
		for (int i = 0; i < Q; i++) {
			ll d = D[i];
			int lo = 0, hi = (int)mg.size() - 1, f = -1;
			while (lo <= hi) {
				int mid = (lo + hi) / 2;
				if (mg[mid].first <= d) { f = mid; lo = mid + 1; }
				else hi = mid - 1;
			}
			if (f >= 0 && d <= mg[f].second) ans[i] = '1';
		}
	}
	cout << ans << "\n";
	return 0;
}
