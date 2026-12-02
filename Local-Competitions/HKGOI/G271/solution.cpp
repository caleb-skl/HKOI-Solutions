// G271 Simple Poker
// A pair beats a high-card hand. Each hand has a key card: for a
// pair, the higher-suit card of the pair's rank; for a high-card
// hand, the higher-rank card. Compare (isPair, keyRank, keySuit)
// lexicographically; suits rank Spades > Hearts > Clubs >
// Diamonds. No draw is possible because all four cards differ.
#include <bits/stdc++.h>
using namespace std;
static int suitVal(const string &s) {
	if (s == "Spades") return 4;
	if (s == "Hearts") return 3;
	if (s == "Clubs") return 2;
	return 1; // Diamonds
}
static int rankVal(const string &s) {
	if (s == "J") return 11;
	if (s == "Q") return 12;
	if (s == "K") return 13;
	if (s == "A") return 14;
	return stoi(s);
}
struct Card { int suit, rank; };
struct HandKey { bool pair; int rank, suit; };
static HandKey keyOf(Card a, Card b) {
	if (a.rank == b.rank) return {true, a.rank, max(a.suit, b.suit)};
	Card hi = a.rank > b.rank ? a : b;
	return {false, hi.rank, hi.suit};
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Card c[4];
	for (int i = 0; i < 4; i++) {
		string s, r;
		if (!(cin >> s >> r)) return 0;
		c[i] = {suitVal(s), rankVal(r)};
	}
	HandKey A = keyOf(c[0], c[1]), B = keyOf(c[2], c[3]);
	bool alice;
	if (A.pair != B.pair) alice = A.pair;
	else if (A.rank != B.rank) alice = A.rank > B.rank;
	else alice = A.suit > B.suit;
	cout << (alice ? "Alice" : "Bob") << "\n";
	return 0;
}
