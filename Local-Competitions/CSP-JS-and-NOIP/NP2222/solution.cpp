// NP2222 - Meow (meow)
// Constructive card game. n stacks, deck a_1..a_m, k
// patterns each with an even total count. Op 1: push the
// top deck card onto a stack; if its top two then match,
// both vanish. Op 2: remove the bottom cards of two
// stacks whose bottoms match. Empty the deck and stacks
// in at most 2m operations.
//
// Three solvers, chosen per test case:
//
// (a) k <= 2n - 2: dedicated-stack strategy. Stacks
//     0..n-2 are working stacks, stack n-1 stays empty
//     forever as a parking stack. Invariant: working
//     stacks have height <= 2 and every pattern is
//     visible in at most one place (one top or one
//     bottom). A card that is a top somewhere is pushed
//     there and cancels; a card that is a bottom
//     somewhere is parked on the dedicated stack and the
//     two bottoms are removed with op 2; an unseen card
//     goes onto a height-1 stack, else an empty working
//     stack (one always exists: otherwise all 2n - 2
//     visible slots would show distinct patterns, but an
//     unseen card's pattern is not among them and there
//     are only k <= 2n - 2 patterns).
//
// (b) k = 2n - 1: first a greedy pass with the same
//     height <= 2 invariant, except that a bottom card
//     with no empty stack available is parked on top of
//     a height-1 stack (creating a temporary double
//     presence, resolved later when that pattern's next
//     card cancels the parked copy). Placement choices
//     use the known deck: among height-1 stacks, bury
//     the card whose next occurrence is farthest away.
//
// (c) If the greedy pass fails, a depth-first search
//     with the greedy move ordering, dead-state
//     memoisation and a node budget re-plans the case.
#include <bits/stdc++.h>
using namespace std;

struct Op {
	int type, a, b; // type 1: (1, a); type 2: (2, a, b)
};

// ---------- stack machine with registrations ----------
struct Machine {
	int n, k;
	vector<array<int, 3>> st; // contents, bottom first
	vector<int> h;            // heights (<= 2 here)
	vector<int> topAt, botAt; // pattern -> stack or -1
	set<int> emptySet, h1Set;
	vector<Op> ops;
	Machine(int n_, int k_) : n(n_), k(k_) {
		st.assign(n, {0, 0, 0});
		h.assign(n, 0);
		topAt.assign(k + 1, -1);
		botAt.assign(k + 1, -1);
		for (int i = 0; i < n; i++) emptySet.insert(i);
	}
	void refreshSet(int i) {
		emptySet.erase(i); h1Set.erase(i);
		if (h[i] == 0) emptySet.insert(i);
		else if (h[i] == 1) h1Set.insert(i);
	}
	// push x onto stack i whose top is not x (no cancel)
	void pushPlain(int i, int x) {
		if (h[i] == 0) { botAt[x] = i; topAt[x] = i; }
		else {
			int y = st[i][h[i] - 1];
			if (topAt[y] == i) topAt[y] = -1;
			topAt[x] = i;
		}
		st[i][h[i]++] = x;
		ops.push_back({1, i, 0});
		refreshSet(i);
	}
	// push x onto stack i whose top is x (pair cancels)
	void pushCancel(int i, int x) {
		h[i]--;
		if (topAt[x] == i) topAt[x] = -1;
		if (h[i] == 0) { if (botAt[x] == i) botAt[x] = -1; }
		else topAt[st[i][h[i] - 1]] = i;
		ops.push_back({1, i, 0});
		refreshSet(i);
	}
	// op 2 on stacks i, j (bottoms equal)
	void op2(int i, int j) {
		int p = st[i][0];
		for (int s : {i, j}) {
			if (botAt[p] == s) botAt[p] = -1;
			if (h[s] == 1) { if (topAt[p] == s) topAt[p] = -1; }
			else {
				int y = st[s][1];
				st[s][0] = y;
				// y becomes the bottom too, unless it already
				// has a bottom presence elsewhere (parked
				// double presence); topAt[y] == s already.
				if (botAt[y] < 0 || botAt[y] == s) botAt[y] = s;
			}
			h[s]--;
			refreshSet(s);
		}
		ops.push_back({2, i, j});
	}
	bool allEmpty() const { return (int)emptySet.size() == n; }
};

// ---------- (a) dedicated-stack strategy ----------
bool solveDedicated(int n, const vector<int>& deck, int k, vector<Op>& out) {
	Machine mc(n, k);
	int W = n - 1; // working stacks 0..W-1; stack W = dedicated
	// (stack W stays in the sets but is filtered out by the
	// "< W" tests below: it is only ever a parking target)
	for (int x : deck) {
		if (x <= k && mc.topAt[x] >= 0 && mc.topAt[x] < W) {
			mc.pushCancel(mc.topAt[x], x);
		} else if (x <= k && mc.botAt[x] >= 0 && mc.botAt[x] < W) {
			int s = mc.botAt[x];
			mc.pushPlain(W, x); // park on dedicated stack
			mc.op2(s, W);
		} else {
			int target = -1;
			for (int i : mc.h1Set) if (i < W) { target = i; break; }
			if (target < 0)
				for (int i : mc.emptySet) if (i < W) { target = i; break; }
			if (target < 0) return false;
			mc.pushPlain(target, x);
		}
	}
	if (!mc.allEmpty()) return false;
	// allEmpty counts the dedicated stack too: it is empty
	out = mc.ops;
	return true;
}

// ---------- (b) greedy for k = 2n - 1 ----------
bool solveGreedy(int n, const vector<int>& deck, int k, vector<Op>& out) {
	int m = (int)deck.size();
	vector<vector<int>> occ(k + 1);
	for (int i = 0; i < m; i++) if (deck[i] >= 1 && deck[i] <= k) occ[deck[i]].push_back(i);
	vector<int> ptr(k + 1, 0);
	auto nextOcc = [&](int pat, int after) -> int {
		if (pat < 1 || pat > k) return m + 1;
		const auto& v = occ[pat];
		int j = ptr[pat];
		while (j < (int)v.size() && v[j] <= after) j++;
		return j < (int)v.size() ? v[j] : m + 1;
	};
	Machine mc(n, k);
	for (int pos = 0; pos < m; pos++) {
		int x = deck[pos];
		if (x >= 1 && x <= k) ptr[x]++; // consume this occurrence for nextOcc semantics
		if (x >= 1 && x <= k && mc.topAt[x] >= 0) {
			mc.pushCancel(mc.topAt[x], x);
		} else if (x >= 1 && x <= k && mc.botAt[x] >= 0) {
			int s = mc.botAt[x];
			if (!mc.emptySet.empty()) {
				int e = *mc.emptySet.begin();
				mc.pushPlain(e, x);
				mc.op2(s, e);
			} else if (!mc.h1Set.empty()) {
				int best = -1, bestScore = -1;
				for (int i : mc.h1Set) {
					int sc = nextOcc(mc.st[i][0], pos);
					if (sc > bestScore || (sc == bestScore && i > best)) { bestScore = sc; best = i; }
				}
				mc.pushPlain(best, x); // park: double presence
			} else return false;
		} else {
			if (!mc.emptySet.empty()) {
				mc.pushPlain(*mc.emptySet.begin(), x);
			} else if (!mc.h1Set.empty()) {
				int best = -1, bestScore = -1;
				for (int i : mc.h1Set) {
					int sc = nextOcc(mc.st[i][0], pos);
					if (sc > bestScore || (sc == bestScore && i > best)) { bestScore = sc; best = i; }
				}
				mc.pushPlain(best, x);
			} else return false;
		}
	}
	// endgame: cascade op 2 on equal bottoms
	while (!mc.allEmpty()) {
		bool did = false;
		unordered_map<int, int> first;
		for (int i = 0; i < n; i++) if (mc.h[i] > 0) {
			int p = mc.st[i][0];
			auto it = first.find(p);
			if (it != first.end()) { mc.op2(it->second, i); did = true; break; }
			first[p] = i;
		}
		if (!did) return false;
	}
	out = mc.ops;
	return (int)out.size() <= 2 * m;
}

// ---------- (c) DFS with greedy ordering ----------
bool solveSearch(int n, const vector<int>& deck, int k, vector<Op>& out) {
	int m = (int)deck.size();
	vector<vector<int>> occ(k + 1);
	for (int i = 0; i < m; i++) if (deck[i] >= 1 && deck[i] <= k) occ[deck[i]].push_back(i);
	auto nextOcc = [&](int pat, int after) -> int {
		if (pat < 1 || pat > k) return m + 1;
		const auto& v = occ[pat];
		auto it = upper_bound(v.begin(), v.end(), after);
		return it == v.end() ? m + 1 : *it;
	};
	struct Frame {
		int pos = 0;
		vector<int> st, h; // st: 3 per stack
		bool entered = false;
		int stage = 0; // 0 = op1 candidates, 1 = op2 pairs, 2 = dead
		vector<int> cands;
		size_t candIdx = 0;
		bool parkPending = false;
		int parkE = -1, parkBot = -1;
		int o2i = 0, o2j = 1;
		int undoOps = 0;
	};
	auto stateKey = [&](const Frame& F) {
		string key;
		key.reserve(4 + n * 13);
		key.append((const char*)&F.pos, sizeof(int));
		for (int i = 0; i < n; i++) {
			key.push_back((char)F.h[i]);
			key.append((const char*)&F.st[3 * i], 3 * sizeof(int));
		}
		return key;
	};
	vector<Op> path;
	vector<Frame> stack;
	unordered_set<string> dead;
	bool memoOn = false;
	long long nodes = 0;
	const long long BUDGET = 2000000;
	Frame root;
	root.pos = 0;
	root.st.assign(3 * n, 0);
	root.h.assign(n, 0);
	stack.push_back(std::move(root));
	while (!stack.empty()) {
		Frame& F = stack.back();
		if (!F.entered) {
			F.entered = true;
			bool empty = true;
			for (int v : F.h) if (v) { empty = false; break; }
			if (F.pos == m && empty) { out = path; return true; }
			if (memoOn && dead.count(stateKey(F))) {
				path.resize(path.size() - F.undoOps);
				stack.pop_back();
				continue;
			}
			if (++nodes > BUDGET) return false;
			if (F.pos < m) {
				int x = deck[F.pos];
				vector<int> tops, bots, h1;
				int firstEmpty = -1;
				for (int i = 0; i < n; i++) {
					if (F.h[i] == 0) { if (firstEmpty < 0) firstEmpty = i; continue; }
					if (F.st[3 * i + F.h[i] - 1] == x) tops.push_back(i);
					if (F.st[3 * i] == x && F.st[3 * i + F.h[i] - 1] != x) bots.push_back(i);
					if (F.h[i] == 1) h1.push_back(i);
				}
				sort(h1.begin(), h1.end(), [&](int a, int b) {
					return nextOcc(F.st[3 * a], F.pos) > nextOcc(F.st[3 * b], F.pos);
				});
				if (!tops.empty()) {
					F.cands = tops;
				} else if (!bots.empty()) {
					if (firstEmpty >= 0) {
						F.parkPending = true;
						F.parkE = firstEmpty;
						F.parkBot = bots[0];
					}
					F.cands = h1;
				} else {
					if (firstEmpty >= 0) F.cands.push_back(firstEmpty);
					for (int i : h1) F.cands.push_back(i);
					if (F.cands.empty())
						for (int i = 0; i < n; i++) if (F.h[i] <= 2) F.cands.push_back(i);
				}
				F.stage = 0;
			} else {
				F.stage = 1;
			}
			F.o2i = 0; F.o2j = 1;
		}
		if (F.stage == 0) {
			int x = deck[F.pos];
			if (F.parkPending) {
				F.parkPending = false;
				Frame C;
				C.pos = F.pos + 1;
				C.st = F.st; C.h = F.h;
				int e = F.parkE, s = F.parkBot;
				C.st[3 * e + C.h[e]++] = x; // park (single card)
				// op2: remove bottoms of s and e
				for (int t : {s, e}) {
					for (int q = 0; q + 1 < C.h[t]; q++) C.st[3 * t + q] = C.st[3 * t + q + 1];
					C.h[t]--;
				}
				C.undoOps = 2;
				path.push_back({1, e, 0});
				path.push_back({2, s, e});
				stack.push_back(std::move(C));
				continue;
			}
			bool descended = false;
			while (F.candIdx < F.cands.size()) {
				int i = F.cands[F.candIdx++];
				if (F.h[i] > 2) continue;
				Frame C;
				C.pos = F.pos + 1;
				C.st = F.st; C.h = F.h;
				C.st[3 * i + C.h[i]++] = x;
				if (C.h[i] >= 2 && C.st[3 * i + C.h[i] - 1] == C.st[3 * i + C.h[i] - 2]) C.h[i] -= 2;
				C.undoOps = 1;
				path.push_back({1, i, 0});
				stack.push_back(std::move(C));
				descended = true;
				break;
			}
			if (descended) continue;
			F.stage = 1;
			continue;
		}
		if (F.stage == 1) {
			bool descended = false;
			for (int i = F.o2i; i < n && !descended; i++) {
				int j0 = (i == F.o2i) ? F.o2j : i + 1;
				for (int j = j0; j < n; j++) {
					if (F.h[i] > 0 && F.h[j] > 0 && F.st[3 * i] == F.st[3 * j]) {
						F.o2i = i; F.o2j = j + 1;
						Frame C;
						C.pos = F.pos;
						C.st = F.st; C.h = F.h;
						for (int t : {i, j}) {
							for (int q = 0; q + 1 < C.h[t]; q++) C.st[3 * t + q] = C.st[3 * t + q + 1];
							C.h[t]--;
						}
						C.undoOps = 1;
						path.push_back({2, i, j});
						stack.push_back(std::move(C));
						descended = true;
						break;
					}
				}
			}
			if (descended) continue;
			F.stage = 2;
			continue;
		}
		// dead end
		dead.insert(stateKey(F));
		memoOn = true;
		path.resize(path.size() - F.undoOps);
		stack.pop_back();
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("meow.in", "r", stdin)) return 0;
	freopen("meow.out", "w", stdout);
	int T;
	if (!(cin >> T)) return 0;
	while (T--) {
		int n, m, k;
		cin >> n >> m >> k;
		vector<int> deck(m);
		for (int i = 0; i < m; i++) cin >> deck[i];
		vector<Op> ops;
		bool ok = false;
		if (n >= 2 && k <= 2 * n - 2) ok = solveDedicated(n, deck, k, ops);
		if (!ok) ok = solveGreedy(n, deck, k, ops);
		if (!ok) ok = solveSearch(n, deck, k, ops);
		cout << ops.size() << "\n";
		for (auto& op : ops) {
			if (op.type == 1) cout << 1 << ' ' << (op.a + 1) << "\n";
			else cout << 2 << ' ' << (op.a + 1) << ' ' << (op.b + 1) << "\n";
		}
	}
	return 0;
}
