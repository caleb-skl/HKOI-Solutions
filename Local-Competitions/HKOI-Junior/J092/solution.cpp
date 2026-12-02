// J092 Dictionary: choose the fewest of the N <= 30 words whose
// letters cover all 26 capitals. Exact branch and bound: drop
// words whose letter mask is a subset of another word's mask,
// then DFS -- branch on the words containing the first uncovered
// letter, prune with the (uncovered letters)/(best single-word
// gain) bound and a memo of masks already failed at a given
// depth. Impossible iff the union of all words is not full.
#include <bits/stdc++.h>
using namespace std;

int N;
vector<unsigned> masks;
vector<string> words;
unsigned FULL;
int best;
vector<int> bestPick, curPick;
unordered_map<unsigned, int> seen; // mask -> smallest depth at which it was visited

int lowerBound(unsigned covered) {
	unsigned rem = FULL & ~covered;
	int cnt = __builtin_popcount(rem);
	int mx = 0;
	for (unsigned m : masks) mx = max(mx, (int)__builtin_popcount(m & rem));
	if (mx == 0) return INT_MAX / 2;
	return (cnt + mx - 1) / mx;
}

void dfs(unsigned covered, int depth) {
	if (covered == FULL) {
		if (depth < best) {
			best = depth;
			bestPick = curPick;
		}
		return;
	}
	if (depth + lowerBound(covered) >= best) return;
	auto it = seen.find(covered);
	if (it != seen.end() && it->second <= depth) return;
	seen[covered] = depth;
	// first uncovered letter
	unsigned rem = FULL & ~covered;
	int letter = __builtin_ctz(rem);
	// candidate words containing it, best new coverage first
	vector<int> cand;
	for (int i = 0; i < (int)masks.size(); i++)
		if (masks[i] & (1u << letter)) cand.push_back(i);
	sort(cand.begin(), cand.end(), [&](int a, int b) {
		return __builtin_popcount(masks[a] & rem) > __builtin_popcount(masks[b] & rem);
	});
	for (int i : cand) {
		curPick.push_back(i);
		dfs(covered | masks[i], depth + 1);
		curPick.pop_back();
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!(cin >> N)) return 0;
	vector<string> in(N);
	for (int i = 0; i < N; i++) cin >> in[i];
	// build masks, drop duplicates and dominated words
	vector<pair<unsigned, string>> items;
	for (auto& w : in) {
		unsigned m = 0;
		for (char ch : w) m |= 1u << (ch - 'A');
		items.push_back({m, w});
	}
	sort(items.begin(), items.end());
	items.erase(unique(items.begin(), items.end(),
		[](const pair<unsigned, string>& a, const pair<unsigned, string>& b) { return a.first == b.first; }),
		items.end());
	vector<pair<unsigned, string>> keep;
	for (auto& a : items) {
		bool dominated = false;
		for (auto& b : items)
			if (a.first != b.first && (a.first & b.first) == a.first) { dominated = true; break; }
		if (!dominated) keep.push_back(a);
	}
	for (auto& p : keep) {
		masks.push_back(p.first);
		words.push_back(p.second);
	}
	FULL = (1u << 26) - 1;
	unsigned all = 0;
	for (unsigned m : masks) all |= m;
	if (all != FULL) {
		cout << "Impossible\n";
		return 0;
	}
	// greedy upper bound
	{
		unsigned covered = 0;
		vector<int> pick;
		while (covered != FULL) {
			int bi = -1, bg = -1;
			for (int i = 0; i < (int)masks.size(); i++) {
				int g = __builtin_popcount(masks[i] & ~covered);
				if (g > bg) { bg = g; bi = i; }
			}
			pick.push_back(bi);
			covered |= masks[bi];
		}
		best = (int)pick.size();
		bestPick = pick;
	}
	dfs(0, 0);
	cout << best << "\n";
	for (int i : bestPick) cout << words[i] << "\n";
	return 0;
}
