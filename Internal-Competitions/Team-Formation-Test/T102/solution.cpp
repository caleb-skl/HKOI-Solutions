// T102 Crossing Bridges at Night
// Path from 1 to N whose edge weights are non-increasing; minimise the
// total. Dijkstra over directed-edge states: dist[e] = shortest total
// of a valid path from 1 ending with edge e. From edge (u,v,w) one may
// continue with any edge (v,x,w') with w' <= w. The first edge is free.
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N, M;
	if (!(cin >> N >> M)) return 0;
	struct E { int u, v; int w; };
	vector<E> es(M);
	vector<vector<int>> out(N + 1); // edge indices by tail (both directions added as separate states)
	vector<tuple<int,int,int>> all; // (from, to, w) directed
	for (int i = 0; i < M; i++) {
		int a, b, t; cin >> a >> b >> t;
		es[i] = {a, b, t};
	}
	for (auto &e : es) {
		all.emplace_back(e.u, e.v, e.w);
		all.emplace_back(e.v, e.u, e.w);
	}
	int D = (int)all.size();
	for (int i = 0; i < D; i++) out[get<0>(all[i])].push_back(i);
	// sort outgoing edges by weight for binary search + prefix Dijkstra:
	// simple approach: for each node keep outgoing edge list sorted by w desc
	for (int v = 1; v <= N; v++)
		sort(out[v].begin(), out[v].end(), [&](int x, int y){ return get<2>(all[x]) > get<2>(all[y]); });
	const long long INF = (1LL << 60);
	vector<long long> dist(D, INF);
	using pli = pair<long long,int>;
	priority_queue<pli, vector<pli>, greater<pli>> pq;
	for (int ei : out[1]) {
		dist[ei] = get<2>(all[ei]);
		pq.emplace(dist[ei], ei);
	}
	// For efficiency, per node maintain pointer of activated edges (those with w <= current)
	vector<size_t> ptr(N + 1, 0);
	vector<long long> best(N + 1, INF); // best dist to reach node v with last weight >= threshold handled via activation
	while (!pq.empty()) {
		auto [d, ei] = pq.top(); pq.pop();
		if (d != dist[ei]) continue;
		int v = get<1>(all[ei]);
		int w = get<2>(all[ei]);
		if (v == N) { cout << d << "\n"; return 0; }
		// activate all edges out of v with weight <= w (sorted desc: advance pointer while w_e > w? we need those with w_e <= w)
		// out[v] sorted descending: skip those > w once (they can never be used from a smaller-or-equal w later? No: later states at v may have LARGER w? dist order: states popped in increasing dist, not w. Use per-node sorted list + for each state scan: M is small (2000), plain scan is fine.
		for (int ej : out[v]) {
			int w2 = get<2>(all[ej]);
			if (w2 > w) continue;
			if (dist[ej] > d + w2) {
				dist[ej] = d + w2;
				pq.emplace(dist[ej], ej);
			}
		}
	}
	return 0;
}
