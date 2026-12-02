// T064 KC Fishing — interactive strategy.
//
// Mechanics (reverse-engineered from the sample session):
//  - Our deck starts as 1..N. Each round both players reveal their top card;
//    equal cards are removed, different cards stay.
//  - C then rotates his deck left by m_i (revealed card included); if the
//    round was a match he removes the revealed card, otherwise he moves it
//    to the very bottom.
//  - We rotate our deck left by n_i (after removing our card on a match).
//
// Strategy: label each card by its starting position in C's deck. C's
// operations permute these labels deterministically (given m_i and the
// round's result): the deck of labels evolves as
//    pop the front label, rotate the rest left by max(m_i - 1, 0),
//    and on a miss push the popped label onto the back.
// So the label at the front next round is computable without knowing any
// card. Each round reveals which card carries the front label; if the next
// front label is already known, its card can be matched for sure, and
// every miss teaches one new label. Hence at most N misses and the game
// always ends within 2N rounds.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
	int n = 0;
	vector<int> bit;
	Fenwick() = default;
	Fenwick(int n_) { init(n_); }
	void init(int n_) { n = n_; bit.assign(n + 1, 0); }
	void add(int idx, int delta) { for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta; }
	int sumPrefix(int idx) const { int s = 0; for (int i = idx + 1; i > 0; i -= i & -i) s += bit[i]; return s; }
	int kth(int k) const { // 0-based order statistic -> index
		int idx = 0, mask = 1;
		while ((mask << 1) <= n) mask <<= 1;
		for (int d = mask; d; d >>= 1) {
			int nxt = idx + d;
			if (nxt <= n && bit[nxt] <= k) { k -= bit[nxt]; idx = nxt; }
		}
		return idx + 1;
	}
};

// The label deck, kept as an explicit sequence.
struct LabelDeck {
	vector<int> a;
	int sz = 0;
	LabelDeck(int n = 0) { init(n); }
	void init(int n) {
		a.resize(n);
		iota(a.begin(), a.end(), 0);
		sz = n;
	}
	int front() const { return a[0]; }
	void applyRound(int m, bool match) {
		int phi = a[0];
		a.erase(a.begin());
		sz--;
		if (sz > 0) {
			int k = max(m - 1, 0) % sz;
			rotate(a.begin(), a.begin() + k, a.end());
		}
		if (!match) { a.push_back(phi); sz++; }
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	// our deck: Fenwick over card slots (card = slot + 1), head = top card
	Fenwick ft(N);
	for (int i = 0; i < N; i++) ft.add(i, 1);
	int headCard = 1;
	int remain = N;
	auto rankOf = [&](int card) { return ft.sumPrefix(card - 1) - 1; };

	LabelDeck L(N);
	vector<int> cardAtLabel(N, -1), labelOfCard(N + 1, -1);
	for (;;) {
		int phi = L.front();
		int c, res;
		if (!(cin >> c)) return 0;
		if (!(cin >> res)) return 0;
		if (res == 2) return 0;
		cardAtLabel[phi] = c;
		labelOfCard[c] = phi;
		int m;
		if (!(cin >> m)) return 0;
		L.applyRound(m, res == 1);
		int target;
		if (L.sz == 0) return 0; // cannot happen (res would be 2)
		int phiNext = L.front();
		if (cardAtLabel[phiNext] != -1) target = cardAtLabel[phiNext];
		else {
			target = -1;
			for (int y = 1; y <= N; y++) if (labelOfCard[y] == -1) { target = y; break; }
		}
		// update our deck and choose n to put target on top
		int newHead, remainAfter = remain;
		if (res == 1) {
			int r = rankOf(headCard);
			ft.add(headCard - 1, -1);
			remainAfter--;
			newHead = ft.kth(r % remainAfter);
		} else newHead = headCard;
		int n = (rankOf(target) - rankOf(newHead) + remainAfter) % remainAfter;
		headCard = target;
		cout << n << "\n" << flush;
		remain = remainAfter;
	}
	return 0;
}
