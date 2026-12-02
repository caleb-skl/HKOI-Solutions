// T163 Model Answer II
// The 100,000 answers repeat with period 10; the key is an unknown
// 10-character string over {A,B,C,D,X}. Strategy (at most 31 score()
// calls, typically ~20):
//   Phase 1: enter all-A, all-B, all-C, all-D blocks, scoring after
//     each, to learn the per-letter counts (stop early once the counts
//     sum to 10; the X count is the remainder).
//   Phase 2: with the most frequent letter beta as baseline (an
//     all-beta block scores rem[beta]), determine positions 1..9 one
//     at a time: enter an otherwise all-beta block with position j set
//     to a test letter l; the score delta is [key_j = l] - [key_j =
//     beta], which is +1, -1 or 0, eliminating at least one candidate
//     per test. Remaining counts prune impossible letters, and the
//     last position follows by elimination.
//   Phase 3: answer every remaining question with the recovered key.
// Validated locally against the sample grader over thousands of
// random keys (see README).
#include "model.h"
#include <algorithm>

namespace {
const char LETTERS[5] = {'A', 'B', 'C', 'D', 'X'};
int entered = 0;
int prevScore = 0;
int scoreCalls = 0;

int doScore() {
	int r = score();
	scoreCalls++;
	int delta = r - prevScore;
	prevScore = r;
	return delta;
}
void enterBlock(const char pat[10]) {
	for (int i = 0; i < 10; i++) answer(pat[i]);
	entered += 10;
}
} // namespace

void take_exam() {
	int rem[5] = {0, 0, 0, 0, 0};
	int sumKnown = 0;
	// Phase 1: per-letter counts
	for (int l = 0; l < 4 && sumKnown < 10; l++) {
		char pat[10];
		for (int i = 0; i < 10; i++) pat[i] = LETTERS[l];
		enterBlock(pat);
		rem[l] = doScore();
		sumKnown += rem[l];
	}
	rem[4] = 10 - sumKnown;
	// baseline = most frequent letter; an all-beta block scores baseCount
	int beta = 0;
	for (int l = 1; l < 5; l++) if (rem[l] > rem[beta]) beta = l;
	int baseCount = rem[beta];
	int key[10];
	for (int i = 0; i < 10; i++) key[i] = -1;
	int undetermined = 10;
	// Phase 2: determine positions
	for (int j = 0; j < 10 && undetermined > 1; j++) {
		if (key[j] != -1) continue;
		// early fill: one letter accounts for all undetermined positions
		int fillLetter = -1;
		for (int l = 0; l < 5; l++) if (rem[l] == undetermined) fillLetter = l;
		if (fillLetter >= 0) {
			for (int i = 0; i < 10; i++) if (key[i] == -1) key[i] = fillLetter;
			rem[fillLetter] = 0;
			undetermined = 0;
			break;
		}
		// candidates for position j: letters with rem > 0
		bool cand[5];
		for (int l = 0; l < 5; l++) cand[l] = rem[l] > 0;
		int determined = -1;
		// test letters in decreasing rem order (excluding beta)
		int order[5] = {0, 1, 2, 3, 4};
		for (int a = 0; a < 5; a++) for (int b = a + 1; b < 5; b++) if (rem[order[b]] > rem[order[a]]) std::swap(order[a], order[b]);
		for (int oi = 0; oi < 5 && determined < 0; oi++) {
			int l = order[oi];
			if (l == beta || !cand[l]) continue;
			char pat[10];
			for (int i = 0; i < 10; i++) pat[i] = LETTERS[beta];
			pat[j] = LETTERS[l];
			enterBlock(pat);
			int delta = doScore() - baseCount;
			if (delta == 1) determined = l;
			else if (delta == -1) determined = beta;
			else cand[l] = false;
		}
		if (determined < 0) {
			// exactly one candidate should remain
			for (int l = 0; l < 5; l++) if (cand[l]) determined = l;
		}
		key[j] = determined;
		rem[determined]--;
		undetermined--;
	}
	if (undetermined == 1) {
		for (int i = 0; i < 10; i++) if (key[i] == -1) {
			for (int l = 0; l < 5; l++) if (rem[l] == 1) key[i] = l;
		}
	}
	// Phase 3: fill with the recovered key
	while (entered < 100000) {
		answer(LETTERS[key[entered % 10]]);
		entered++;
	}
}
