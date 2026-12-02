// T161 Apple Race
// Choose a subset of trees minimising total climbing cost (S = 1, T = 2)
// such that for every checkpoint i, at least i distinct apple types are
// collected among chosen trees with index <= P_i. Output the minimum
// cost and the number of chosen trees, then the chosen trees (the page's
// prose output spec differs; the samples' format is followed — see
// README), or "Lose" if impossible.
//
// Reformulation: climbing extra trees of an already-collected type is
// useless, so each type is used at most once, at one of its occurrences;
// type tau assigned to checkpoint i needs an occurrence <= P_i and costs
// 1 if tau has an S-occurrence <= P_i, else 2. The checkpoints' demands
// are cumulative and the types' availability sets are suffixes of the
// checkpoint order, so a greedy works: sweep positions in order,
// maintaining the pool of seen-but-unassigned types split into
// cost-1 types (an S-occurrence seen) and cost-2 types (only T seen).
// At each checkpoint, assign while the count is short: prefer a cost-1
// type (it can never get cheaper, and cost-2 types may become cost-1
// later); among cost-2 types assign the one whose next S-occurrence is
// latest (least to lose). Validated against brute force (see README).
#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	// Token-based parse that accepts both the prose format (one line of
	// height characters, one line of types) and the samples' format
	// (one "height type" pair per line).
	vector<string> toks;
	string tok;
	while (cin >> tok) toks.push_back(tok);
	if (toks.size() < 2) return 0;
	size_t ptr = 0;
	int N = stoi(toks[ptr++]);
	int K = stoi(toks[ptr++]);
	vector<int> height; // 1 for S, 2 for T
	vector<int> typeRaw;
	vector<int> P;
	auto isInt = [](const string &s) {
		if (s.empty()) return false;
		for (char ch : s) if (!isdigit(ch) && !(ch == '-' )) return false;
		return true;
	};
	while (ptr < toks.size()) {
		const string &s = toks[ptr++];
		bool allST = !s.empty() && all_of(s.begin(), s.end(), [](char ch) { return ch == 'S' || ch == 'T'; });
		if (allST && (int)height.size() < N) {
			for (char ch : s) if ((int)height.size() < N) height.push_back(ch == 'S' ? 1 : 2);
		} else if (isInt(s)) {
			int v = stoi(s);
			if ((int)typeRaw.size() < N) typeRaw.push_back(v);
			else if ((int)P.size() < K) P.push_back(v);
		}
	}
	if ((int)height.size() != N || (int)typeRaw.size() != N || (int)P.size() != K) return 0;
	// compress types
	vector<int> vals = typeRaw;
	sort(vals.begin(), vals.end());
	vals.erase(unique(vals.begin(), vals.end()), vals.end());
	int V = vals.size();
	vector<int> tp(N);
	for (int i = 0; i < N; i++) tp[i] = lower_bound(vals.begin(), vals.end(), typeRaw[i]) - vals.begin();
	const int INF_INT = INT_MAX;
	vector<int> nextS(V, INF_INT); // first S-occurrence position (1-based) of the type
	for (int i = 0; i < N; i++) if (height[i] == 1 && nextS[tp[i]] == INF_INT) nextS[tp[i]] = i + 1;
	vector<int> state(V, 0); // 0 unseen, 1 avail cost-1, 2 avail cost-2, 3 assigned
	vector<int> sPos(V, -1), tPos(V, -1);
	vector<int> avail1; // stack of types
	using pii = pair<int,int>;
	priority_queue<pii> avail2; // (nextS, type), max-heap
	vector<int> chosen;
	long long total = 0;
	int assigned = 0;
	int sweep = 0; // trees processed: positions 1..sweep
	for (int i = 1; i <= K; i++) {
		int target = P[i - 1];
		while (sweep < target) {
			int pos = sweep + 1; // 1-based
			int t = tp[sweep];
			int c = height[sweep];
			if (state[t] == 0) {
				tPos[t] = pos;
				if (c == 1) { state[t] = 1; sPos[t] = pos; avail1.push_back(t); }
				else { state[t] = 2; avail2.push({nextS[t], t}); }
			} else if (state[t] == 2 && c == 1) {
				state[t] = 1; sPos[t] = pos; avail1.push_back(t);
			}
			sweep++;
		}
		while (assigned < i) {
			int t = -1, cost = 0, pos = -1;
			while (!avail1.empty()) {
				int cand = avail1.back(); avail1.pop_back();
				if (state[cand] == 1) { t = cand; break; }
			}
			if (t >= 0) { cost = 1; pos = sPos[t]; }
			else {
				while (!avail2.empty()) {
					auto [ns, cand] = avail2.top(); avail2.pop();
					if (state[cand] == 2) { t = cand; break; }
				}
				if (t >= 0) { cost = 2; pos = tPos[t]; }
			}
			if (t < 0) { cout << "Lose\n"; return 0; }
			state[t] = 3;
			assigned++;
			total += cost;
			chosen.push_back(pos);
		}
	}
	sort(chosen.begin(), chosen.end());
	cout << total << ' ' << chosen.size() << "\n";
	for (size_t i = 0; i < chosen.size(); i++) {
		if (i) cout << ' ';
		cout << chosen[i];
	}
	if (!chosen.empty()) cout << "\n";
	return 0;
}
