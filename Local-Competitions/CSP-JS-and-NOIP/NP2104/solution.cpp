// NP2104 - Little Bear's Fruit Basket (fruit)
// Blocks are maximal runs of equal values. Each round
// takes the leftmost remaining fruit of every block
// simultaneously; then empty blocks vanish and equal
// neighbours merge. A linked list of blocks, each with
// its own queue of fruit numbers, simulates this in
// O(n) total: every round visits each live block once,
// and the number of block-round incidences is O(n)
// because merging only shrinks the block count.
#include <bits/stdc++.h>
using namespace std;

struct Block {
	int type;
	list<int> items;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	if (!freopen("fruit.in", "r", stdin)) return 0;
	freopen("fruit.out", "w", stdout);
	int n;
	if (!(cin >> n)) return 0;
	list<Block> blocks;
	for (int i = 1; i <= n; i++) {
		int x; cin >> x;
		if (!blocks.empty() && blocks.back().type == x) blocks.back().items.push_back(i);
		else blocks.push_back(Block{x, {i}});
	}
	vector<int> basket;
	basket.reserve(n);
	while (!blocks.empty()) {
		basket.clear();
		for (auto& b : blocks) {
			basket.push_back(b.items.front());
			b.items.pop_front();
		}
		for (size_t i = 0; i < basket.size(); i++) {
			if (i) cout << ' ';
			cout << basket[i];
		}
		cout << '\n';
		// rebuild: drop empty blocks, merge equal neighbours
		list<Block> next;
		for (auto& b : blocks) {
			if (b.items.empty()) continue;
			if (!next.empty() && next.back().type == b.type) {
				next.back().items.splice(next.back().items.end(), b.items);
			} else {
				next.push_back(Block{b.type, {}});
				next.back().items.splice(next.back().items.end(), b.items);
			}
		}
		blocks.swap(next);
	}
	return 0;
}
