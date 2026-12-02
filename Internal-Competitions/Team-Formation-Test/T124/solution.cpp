// T124 Debug!
// The bug moves along a fixed simple cycle (length L >= 2000) on the
// 200x200 grid, one cell per second. search(x, y) at second s returns 0
// if the bug is there, t > 0 if it last visited the cell t seconds ago,
// and -1 if the cell is not on the cycle.
//
// Every search of an on-cycle cell reveals the cell's visit-time residue
// class: the cell is visited exactly at the seconds congruent to
// (s - t) modulo L. The bug at second s+1 is on the cell whose class is
// (s + 1) mod L, so once phases are tracked modulo L, the bug can be
// intercepted by searching the known cell whose class comes due next;
// probing new cells (in a shuffled order) in the meantime accumulates
// phases and shrinks the expected wait to about L / (known phases).
//
// If L = -1 it is learned first. Phases are recorded as exact offsets
// from a reference visit. The cell whose last visit is oldest (smallest
// offset) is due next; re-probing it after a gap shorter than L shows
// either no visit (answer grows by the gap) or exactly one visit, in
// which case L = (previous answer + gap) - answer exactly. Because the
// oldest-visit cell is re-probed within a window shorter than 2L, at
// most one visit can be involved. Once L is known, all recorded offsets
// convert to residue classes and interception proceeds as above.
#include <bits/stdc++.h>
using namespace std;

#ifdef __cplusplus
extern "C" {
#endif
int search(int x, int y);
void findBug(int L);
#ifdef __cplusplus
}
#endif

void findBug(int L) {
	const int N = 200;
	vector<pair<int, int>> order;
	order.reserve(N * N);
	for (int i = 1; i <= N; i++)
		for (int j = 1; j <= N; j++) order.emplace_back(i, j);
	mt19937 rng(20261201);
	shuffle(order.begin(), order.end(), rng);
	size_t nextProbe = 0;

	long long second = 0; // searches made so far
	auto doSearch = [&](int x, int y) -> int {
		second++;
		return search(x, y);
	};

	// Phase A: find the first on-cycle cell c0.
	int c0x = -1, c0y = -1;
	long long lv0 = 0; // a second (on our clock) at which the bug was at c0
	while (c0x < 0) {
		auto [x, y] = order[nextProbe++];
		int t = doSearch(x, y);
		if (t == 0) return;
		if (t > 0) {
			c0x = x; c0y = y;
			lv0 = second - t;
		}
	}

	long long knownL = L;
	map<long long, pair<int, int>> known;    // residue class (absolute second mod L) -> cell
	map<long long, pair<int, int>> rawKnown; // exact offset from lv0 -> cell
	rawKnown[0] = {c0x, c0y};
	if (knownL > 0) known[((lv0 % knownL) + knownL) % knownL] = {c0x, c0y};

	auto convertRaw = [&]() {
		for (auto &kv : rawKnown) {
			long long cls = ((lv0 + kv.first) % knownL + knownL) % knownL;
			known[cls] = kv.second;
		}
		rawKnown.clear();
	};

	// Unknown-L learning state: the target is the recorded cell with the
	// smallest offset (oldest last visit, hence due next).
	long long tgtOff = 0;
	int tgtX = c0x, tgtY = c0y;
	long long lastTgtSecond = second;
	int lastTgtT = (int)(second - lv0);
	long long sinceTgt = 0;
	const long long REPROBE = 97;
	bool learningDone = (knownL > 0);

	if (!learningDone) {
		// Phase A2: probe until 60 on-cycle cells are recorded (or 2500
		// probes), tracking the oldest-visit cell.
		long long probes = 0;
		while ((long long)rawKnown.size() < 60 && probes < 2500 && nextProbe < order.size()) {
			auto [x, y] = order[nextProbe++];
			int t = doSearch(x, y);
			probes++;
			if (t == 0) return;
			if (t > 0) {
				long long off = (second - t) - lv0;
				rawKnown[off] = {x, y};
				if (off < tgtOff) {
					tgtOff = off; tgtX = x; tgtY = y;
				}
			}
		}
		// Fresh baseline probe of the target: from here on, consecutive
		// target probes are at most REPROBE + 1 seconds apart (< L), so a
		// discrepancy in the answers means exactly one visit, giving L.
		{
			int t = doSearch(tgtX, tgtY);
			if (t == 0) return;
			lastTgtSecond = second;
			lastTgtT = t;
			sinceTgt = 0;
		}
	}

	while (true) {
		if (knownL > 0) {
			long long target = (second + 1) % knownL;
			auto it = known.find(target);
			if (it != known.end()) {
				int t = doSearch(it->second.first, it->second.second);
				if (t == 0) return;
				known[((second - t) % knownL + knownL) % knownL] = it->second; // repair; should not happen
				continue;
			}
			if (nextProbe >= order.size()) {
				int t = doSearch(c0x, c0y);
				if (t == 0) return;
				continue;
			}
			auto [x, y] = order[nextProbe++];
			int t = doSearch(x, y);
			if (t == 0) return;
			if (t > 0) known[((second - t) % knownL + knownL) % knownL] = {x, y};
		} else {
			// Learning mode: re-probe the target every REPROBE searches;
			// probe fresh cells in between (recording their offsets).
			if (sinceTgt >= REPROBE || nextProbe >= order.size()) {
				long long gap = second + 1 - lastTgtSecond;
				int t = doSearch(tgtX, tgtY);
				if (t == 0) return;
				sinceTgt = 0;
				if ((long long)t != (long long)lastTgtT + gap) {
					long long learned = (long long)lastTgtT + gap - t;
					if (learned >= 2000 && learned <= 40000) {
						knownL = learned;
						convertRaw();
					}
				}
				lastTgtSecond = second;
				lastTgtT = t;
				continue;
			}
			auto [x, y] = order[nextProbe++];
			int t = doSearch(x, y);
			if (t == 0) return;
			sinceTgt++;
			if (t > 0) {
				rawKnown[(second - t) - lv0] = {x, y};
				// A freshly probed cell older (larger t) than the target's
				// projected current age is due sooner: switch target to it.
				long long tgtAge = (long long)lastTgtT + (second - lastTgtSecond);
				if ((long long)t > tgtAge) {
					tgtX = x; tgtY = y;
					lastTgtSecond = second; lastTgtT = t;
					sinceTgt = 0;
				}
			}
		}
	}
}
