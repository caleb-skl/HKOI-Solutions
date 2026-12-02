// NP2111 - Airport (airport)
// For one zone, process flights in arrival order and
// give each flight the smallest bridge index that is
// free at its arrival (its "layer"). With k bridges,
// FCFS parks exactly the flights with layer <= k:
// if layer_i <= k, the layers present at its arrival
// are distinct and miss layer_i, so fewer than k
// bridges are busy; if layer_i > k, layers 1..k are
// all present and busy. Hence f(k) = #{layer <= k},
// computed for all k from the layer counts, and the
// answer is max_k f1(k) + f2(n - k).
#include <bits/stdc++.h>
using namespace std;

// returns pref where pref[k] = flights parked with k
// bridges, for k = 0..layers; total flights = m
vector<int> layerPref(vector<pair<int,int>> flights) {
	sort(flights.begin(), flights.end());
	priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> busy; // (end, layer)
	priority_queue<int, vector<int>, greater<int>> freeLayers;
	int curMax = 0;
	vector<int> cnt(flights.size() + 2, 0);
	for (auto& fl : flights) {
		int a = fl.first, b = fl.second;
		while (!busy.empty() && busy.top().first <= a) {
			freeLayers.push(busy.top().second);
			busy.pop();
		}
		int layer;
		if (!freeLayers.empty()) { layer = freeLayers.top(); freeLayers.pop(); }
		else layer = ++curMax;
		cnt[layer]++;
		busy.push({b, layer});
	}
	vector<int> pref(curMax + 1, 0);
	for (int k = 1; k <= curMax; k++) pref[k] = pref[k - 1] + cnt[k];
	return pref;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("airport.in", "r", stdin)) return 0;
	freopen("airport.out", "w", stdout);
	int n, m1, m2;
	if (!(cin >> n >> m1 >> m2)) return 0;
	vector<pair<int,int>> f1(m1), f2(m2);
	for (auto& p : f1) cin >> p.first >> p.second;
	for (auto& p : f2) cin >> p.first >> p.second;
	vector<int> pref1 = layerPref(f1), pref2 = layerPref(f2);
	auto F = [&](const vector<int>& pref, int total, int k) {
		if (k >= (int)pref.size()) return total;
		return pref[k];
	};
	int ans = 0;
	for (int k = 0; k <= n; k++) {
		ans = max(ans, F(pref1, m1, k) + F(pref2, m2, n - k));
	}
	cout << ans << "\n";
	return 0;
}
