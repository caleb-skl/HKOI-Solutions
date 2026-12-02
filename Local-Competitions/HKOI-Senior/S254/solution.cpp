// S254 Faultline of the Earthquake
// Cities (r, c), 1 <= c <= r <= N; roads (r,c)-(r+1,c), (r,c)-(r+1,c+1),
// (r,c)-(r,c+1). With (u, v) = (r, r - c) and w = c the distance is the hex
// distance max(|du|, |dv|, |dw|). A faultline is a geodesic; every geodesic
// has a dominant axis (one of u, v, w changes by +-1 at every step, the
// other two coordinates monotone). In family coordinates (t, y) the path
// is a monotone staircase with steps 0/+1. Sensor i forbids, at column t,
// the open interval (lo_i(t), hi_i(t)) of y values, and the path touches
// sensor i iff y(t) equals lo_i(t) or hi_i(t) at some column of the closed
// window [c_i - D_i, c_i + D_i]. The solver tries each axis family:
// schedule touch points in deadline order (checking corridor connectivity
// by interval-set DP), connect them inside the corridor, then verify all
// readings exactly.
#include <bits/stdc++.h>
using namespace std;
using Iv = vector<pair<int, int>>; // sorted disjoint intervals

Iv mergeIv(Iv v) {
	if (v.empty()) return v;
	sort(v.begin(), v.end());
	Iv r;
	for (auto& p : v) {
		if (!r.empty() && p.first <= r.back().second + 1) r.back().second = max(r.back().second, p.second);
		else r.push_back(p);
	}
	return r;
}
Iv intersectIv(const Iv& A, const Iv& B) {
	Iv r;
	size_t i = 0, j = 0;
	while (i < A.size() && j < B.size()) {
		int lo = max(A[i].first, B[j].first), hi = min(A[i].second, B[j].second);
		if (lo <= hi) r.push_back({lo, hi});
		if (A[i].second < B[j].second) i++;
		else j++;
	}
	return r;
}
Iv dilateIv(const Iv& A) { // y -> {y, y+1} predecessors inverted: values reachable in one step forward
	Iv v;
	for (auto& p : A) v.push_back({p.first, p.second + 1});
	return mergeIv(v);
}
Iv predIv(const Iv& A) { // values that can step into A: {y : y in A or y+1 in A}
	Iv v;
	for (auto& p : A) v.push_back({p.first - 1, p.second});
	return mergeIv(v);
}
bool containsIv(const Iv& A, int y) {
	for (auto& p : A) {
		if (y < p.first) return false;
		if (y <= p.second) return true;
	}
	return false;
}

int N, M;
struct Sensor { int u, v, w, D; };
vector<Sensor> S;

struct Fam {
	int tLo, tHi;
	// per sensor: centre, C1, S1, C2, S2 with lo(t) = max(C1, t + S1), hi(t) = min(C2, t + S2)
	struct SP { int c, C1, S1, C2, S2, D; };
	vector<SP> sp;
	int domLo(int t) const { return fam == 0 ? 0 : (fam == 1 ? t + 1 : t); }
	int domHi(int t) const { return fam == 0 ? t - 1 : N; }
	int fam;
	pair<int, int> toUV(int t, int y) const {
		if (fam == 0) return {t, y};
		if (fam == 1) return {y, t};
		return {y, y - t};
	}
	int lo(const SP& s, int t) const { return max(s.C1, t + s.S1); }
	int hi(const SP& s, int t) const { return min(s.C2, t + s.S2); }
	Iv allowed(int t) const {
		Iv forb;
		for (auto& s : sp) {
			if (abs(t - s.c) >= s.D) continue;
			int L = lo(s, t) + 1, R = hi(s, t) - 1;
			if (L <= R) forb.push_back({L, R});
		}
		forb = mergeIv(forb);
		Iv r;
		int cur = domLo(t), top = domHi(t);
		for (auto& p : forb) {
			if (p.first > cur) r.push_back({cur, min(p.first - 1, top)});
			cur = max(cur, p.second + 1);
			if (cur > top) break;
		}
		if (cur <= top) r.push_back({cur, top});
		return r;
	}
	Iv forwardSet(int ta, int ya, int tb) const {
		Iv G = {{ya, ya}};
		for (int t = ta + 1; t <= tb; t++) {
			G = intersectIv(allowed(t), dilateIv(G));
			if (G.empty()) break;
		}
		return G;
	}
	bool connect(int ta, int ya, int tb, int yb) const {
		if (ta == tb) return ya == yb;
		return containsIv(forwardSet(ta, ya, tb), yb);
	}
	// extract path points (t, y) for t in [ta, tb] joining the two touches
	vector<pair<int, int>> extract(int ta, int ya, int tb, int yb) const {
		vector<pair<int, int>> pts;
		if (ta == tb) { pts.push_back({ta, ya}); return pts; }
		int len = tb - ta;
		vector<Iv> B(len + 1);
		B[len] = {{yb, yb}};
		for (int t = tb - 1; t >= ta; t--)
			B[t - ta] = intersectIv(allowed(t), predIv(B[t - ta + 1]));
		int y = ya;
		pts.push_back({ta, ya});
		for (int t = ta + 1; t <= tb; t++) {
			int yy = y;
			if (!containsIv(B[t - ta], yy)) yy = y + 1;
			y = yy;
			pts.push_back({t, y});
		}
		return pts;
	}
};


// Exact DP over columns with a touched-bitmask over currently open sensors.
// Used when the number of simultaneously open windows is small (<= 16).
// Returns the path points (t, y) or an empty vector on failure.
vector<pair<int, int>> exactDP(const Fam& F) {
	int T0 = F.tLo, T1 = F.tHi;
	int Mloc = M;
	vector<int> ws(Mloc), we(Mloc);
	for (int i = 0; i < Mloc; i++) {
		ws[i] = max(T0, F.sp[i].c - S[i].D);
		we[i] = min(T1, F.sp[i].c + S[i].D);
		if (ws[i] > we[i]) return {};
	}
	// open sensor lists per column
	vector<vector<int>> open(T1 + 2);
	int maxOpen = 0;
	for (int t = T0; t <= T1; t++) {
		for (int i = 0; i < Mloc; i++) if (ws[i] <= t && t <= we[i]) open[t].push_back(i);
		maxOpen = max(maxOpen, (int)open[t].size());
	}
	if (maxOpen > 16) return {};
	int maxWs = T0;
	for (int i = 0; i < Mloc; i++) maxWs = max(maxWs, ws[i]);
	auto touchMask = [&](int t, int y) {
		int mask = 0;
		for (int j = 0; j < (int)open[t].size(); j++) {
			int i = open[t][j];
			int L = F.lo(F.sp[i], t), H = F.hi(F.sp[i], t);
			bool hit;
			if (abs(t - F.sp[i].c) < S[i].D) hit = (y == L || y == H);
			else hit = (L <= y && y <= H);
			if (hit) mask |= (1 << j);
		}
		return mask;
	};
	auto deadlineOk = [&](int t, int mask) {
		for (int j = 0; j < (int)open[t].size(); j++) {
			int i = open[t][j];
			if (we[i] == t && !(mask & (1 << j))) return false;
		}
		return true;
	};
	const long long STATE_CAP = 600000;
	// state key: ((y + 1) << 20) | mask ; y = -1 => not started (mask = 0)
	vector<unordered_map<long long, long long>> parent(T1 + 2);
	unordered_map<long long, char> cur, nxt;
	cur[(0LL << 20) | 0] = 1; // y = -1 -> y + 1 = 0
	// we process column by column; states in cur are "at column t" after touches at t
	// initialise at T0: expand the not-started state into starts at T0 as separate states
	auto expandStarts = [&](unordered_map<long long, char>& states, int t, long long fromKey,
	                        unordered_map<long long, long long>& par) {
		for (auto& iv : F.allowed(t)) {
			for (int y = iv.first; y <= iv.second; y++) {
				int mask = touchMask(t, y);
				if (!deadlineOk(t, mask)) continue;
				long long key = ((long long)(y + 1) << 20) | (unsigned)mask;
				if (!states.count(key)) { states[key] = 1; par[key] = fromKey; }
			}
		}
	};
	{
		unordered_map<long long, char> init;
		init[(0LL << 20) | 0] = 1;
		// not-started at T0 survives only if no deadline at T0
		bool anyDeadline = false;
		for (int i = 0; i < Mloc; i++) if (we[i] == T0) anyDeadline = true;
		unordered_map<long long, char> states;
		if (!anyDeadline) states[(0LL << 20) | 0] = 1;
		expandStarts(states, T0, (0LL << 20) | 0, parent[T0]);
		cur = states;
	}
	auto isComplete = [&](int t, long long key) {
		int y = (int)(key >> 20) - 1;
		if (y < 0) return false;
		if (t < maxWs) return false;
		int mask = (int)(key & 0xFFFFF);
		return mask == (1 << (int)open[t].size()) - 1;
	};
	for (int t = T0; t <= T1; t++) {
		for (auto& kv : cur) if (isComplete(t, kv.first)) {
			// reconstruct
			vector<pair<int, int>> pts;
			long long key = kv.first;
			for (int tt = t; tt >= T0; tt--) {
				int y = (int)(key >> 20) - 1;
				if (y < 0) break;
				pts.push_back({tt, y});
				auto it = parent[tt].find(key);
				if (it == parent[tt].end()) break;
				key = it->second;
			}
			reverse(pts.begin(), pts.end());
			return pts;
		}
		if (t == T1) break;
		nxt.clear();
		// remap helper: touched mask at t -> mask at t+1 (same sensor ids)
		auto remap = [&](int mask) {
			int nmask = 0;
			for (int j = 0; j < (int)open[t + 1].size(); j++) {
				int i = open[t + 1][j];
				for (int k = 0; k < (int)open[t].size(); k++)
					if (open[t][k] == i && (mask & (1 << k))) { nmask |= (1 << j); break; }
			}
			return nmask;
		};
		for (auto& kv : cur) {
			long long key = kv.first;
			int y = (int)(key >> 20) - 1;
			int mask = (int)(key & 0xFFFFF);
			if (y < 0) {
				// stay not started (deadline at t+1 checked when states are used;
				// a not-started state is only kept if no sensor has we == t+1)
				bool anyDeadline = false;
				for (int i = 0; i < Mloc; i++) if (we[i] == t + 1) anyDeadline = true;
				if (!anyDeadline) {
					long long nk = (0LL << 20) | 0;
					if (!nxt.count(nk)) { nxt[nk] = 1; parent[t + 1][nk] = key; }
				}
				expandStarts(nxt, t + 1, key, parent[t + 1]);
			} else {
				Iv al = F.allowed(t + 1);
				for (int y2 = y; y2 <= y + 1; y2++) {
					if (!containsIv(al, y2)) continue;
					int nmask = remap(mask) | touchMask(t + 1, y2);
					if (!deadlineOk(t + 1, nmask)) continue;
					long long nk = ((long long)(y2 + 1) << 20) | (unsigned)nmask;
					if (!nxt.count(nk)) { nxt[nk] = 1; parent[t + 1][nk] = key; }
				}
			}
			if ((long long)nxt.size() > STATE_CAP) return {};
		}
		cur = nxt;
		if (cur.empty()) return {};
	}
	return {};
}

int hexDist(int u1, int v1, int u2, int v2) {
	int du = abs(u1 - u2), dv = abs(v1 - v2), dw = abs((u1 - v1) - (u2 - v2));
	return max({du, dv, dw});
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N >> M)) return 0;
	S.resize(M);
	for (int i = 0; i < M; i++) {
		int x, y, d;
		cin >> x >> y >> d;
		S[i] = {x, x - y, y, d}; // u = r, v = r - c, w = c
	}
	vector<pair<int, int>> answer; // (r, c)
	for (int fam = 0; fam < 3 && answer.empty(); fam++) {
		Fam F;
		F.fam = fam;
		if (fam == 0) { F.tLo = 1; F.tHi = N; }
		else if (fam == 1) { F.tLo = 0; F.tHi = N - 1; }
		else { F.tLo = 1; F.tHi = N; }
		F.sp.resize(M);
		for (int i = 0; i < M; i++) {
			auto& s = S[i];
			auto& p = F.sp[i];
			if (fam == 0) p = {s.u, s.v - s.D, -s.w - s.D, s.v + s.D, -s.w + s.D, s.D};
			else if (fam == 1) p = {s.v, s.u - s.D, s.w - s.D, s.u + s.D, s.w + s.D, s.D};
			else p = {s.w, s.u - s.D, s.v - s.D, s.u + s.D, s.v + s.D, s.D};
		}
		// order sensors by window end, then window start
		vector<int> ord(M);
		iota(ord.begin(), ord.end(), 0);
		sort(ord.begin(), ord.end(), [&](int a, int b) {
			int ea = F.sp[a].c + S[a].D, eb = F.sp[b].c + S[b].D;
			if (ea != eb) return ea < eb;
			return F.sp[a].c - S[a].D < F.sp[b].c - S[b].D;
		});
		// DFS scheduling of touch points
		struct Touch { int tau, y; };
		vector<Touch> touches;
		long long budget = 400000;
		function<bool(int)> dfs = [&](int idx) -> bool {
			if (idx == M) return true;
			if (budget-- <= 0) return false;
			int i = ord[idx];
			auto& p = F.sp[i];
			int wLo = max({F.tLo, p.c - S[i].D, touches.empty() ? F.tLo : touches.back().tau});
			int wHi = min(F.tHi, p.c + S[i].D);
			for (int tau = wHi; tau >= wLo; tau--) {
				int L = F.lo(p, tau), H = F.hi(p, tau);
				if (L > H) continue;
				Iv base = F.allowed(tau);
				base = intersectIv(base, Iv{{L, H}});
				if (!touches.empty()) {
					auto& pr = touches.back();
					if (tau == pr.tau) base = intersectIv(base, Iv{{pr.y, pr.y}});
					else base = intersectIv(base, F.forwardSet(pr.tau, pr.y, tau));
				}
				if (base.empty()) continue;
				vector<int> candYs;
				if (abs(tau - p.c) < S[i].D) {
					// interior column: touch only at the boundary values
					if (containsIv(base, L)) candYs.push_back(L);
					if (H != L && containsIv(base, H)) candYs.push_back(H);
				} else {
					// window-edge column: every y in [L, H] is at distance D
					int loY = base.front().first, hiY = base.back().second;
					candYs.push_back(loY);
					if (hiY != loY) candYs.push_back(hiY);
					int mid = touches.empty() ? loY : min(max(touches.back().y, loY), hiY);
					if (mid != loY && mid != hiY && containsIv(base, mid)) candYs.push_back(mid);
				}
				for (int y : candYs) {
					touches.push_back({tau, y});
					if (dfs(idx + 1)) return true;
					touches.pop_back();
					if (budget <= 0) return false;
				}
			}
			return false;
		};
		auto verifyPts = [&](const vector<pair<int, int>>& pts) {
			vector<pair<int, int>> uv;
			for (auto& pt : pts) uv.push_back(F.toUV(pt.first, pt.second));
			for (int i = 0; i < M; i++) {
				int best = INT_MAX;
				for (auto& q : uv) best = min(best, hexDist(q.first, q.second, S[i].u, S[i].v));
				if (best != S[i].D) return false;
			}
			for (auto& q : uv) answer.push_back({q.first, q.first - q.second}); // r = u, c = u - v
			return true;
		};
		bool done = false;
		if (dfs(0)) {
			// build the path through the touches
			vector<pair<int, int>> pts; // (t, y)
			for (size_t k = 0; k < touches.size(); k++) {
				if (k == 0) pts.push_back({touches[0].tau, touches[0].y});
				else {
					auto seg = F.extract(touches[k - 1].tau, touches[k - 1].y, touches[k].tau, touches[k].y);
					pts.insert(pts.end(), seg.begin() + 1, seg.end());
				}
			}
			done = verifyPts(pts);
		}
		if (!done) {
			auto pts = exactDP(F);
			if (!pts.empty()) verifyPts(pts);
		}
	}
	cout << answer.size() << "\n";
	for (auto& p : answer) cout << p.first << ' ' << p.second << "\n";
	return 0;
}
