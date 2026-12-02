// J104 Reading Books: each week, in student order, a student
// returns his book and borrows the largest available book other
// than the one he just returned. The books available to him are
// exactly the current shelf (his returned book is the only
// addition and it is forbidden), so every pick is the shelf
// maximum. After week 1 the shelf holds books N+1..M (descending
// order b_1 >= ... >= b_M); its maximum is always the single
// rotating book among the top N+1, and the deeper books are
// never picked again. Hence the pick sequence is exactly
// b_1, b_2, ..., b_{N+1} repeating. Student i reads b_i in
// week 1, and over any N+1 consecutive weeks reads each of the
// top N+1 books once; with K = q(N+1) + r the winner's total is
// q * S plus the best length-r window of consecutive books
// (cyclically) ending at a student's first book, where S is the
// sum of the top N+1 books. (The statement's prose requires
// M > N; should M <= N occur anyway, a direct simulation is
// used as a fallback.)
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 N, M, K;
	if (!(cin >> N >> M >> K)) return 0;
	vector<i64> pages(M);
	for (int i = 0; i < M; i++) cin >> pages[i]; // ascending
	if (K == 0) {
		cout << 0 << "\n";
		return 0;
	}
	if (M > N) {
		// descending top N+1 books: b[0] >= b[1] >= ... >= b[N]
		vector<i64> b(N + 1);
		for (int i = 0; i <= N; i++) b[i] = pages[M - 1 - i];
		i64 S = 0;
		for (i64 v : b) S += v;
		i64 q = K / (N + 1), r = K % (N + 1);
		i64 ans = q * S;
		if (r > 0) {
			// window for student i (0-indexed): the r books with
			// cyclic indices i, i-1, ..., i-r+1 (mod N+1)
			vector<i64> pref(2 * (N + 1) + 1, 0);
			for (int i = 0; i < 2 * (N + 1); i++) pref[i + 1] = pref[i] + b[i % (N + 1)];
			i64 best = 0;
			for (int i = 0; i < N; i++) {
				// sum of b[(i - r + 1 .. i) mod (N+1)]
				int start = (i - (int)r + 1) % (int)(N + 1);
				if (start < 0) start += (int)(N + 1);
				i64 w = pref[start + r] - pref[start];
				best = max(best, w);
			}
			ans += best;
		}
		cout << ans << "\n";
		return 0;
	}
	// Fallback for M <= N (excluded by the prose): direct
	// simulation; a student who cannot borrow reads nothing and
	// holds nothing the following week.
	multiset<i64> shelf(pages.begin(), pages.end());
	vector<i64> held(N, -1), total(N, 0);
	for (i64 w = 0; w < K; w++) {
		for (int i = 0; i < N; i++) {
			i64 forbidden = held[i];
			if (forbidden >= 0) shelf.insert(forbidden);
			held[i] = -1;
			if (!shelf.empty()) {
				auto it = prev(shelf.end());
				if (*it == forbidden && shelf.count(forbidden) == 1) {
					if (shelf.size() == 1) it = shelf.end();
					else it = prev(prev(shelf.end()));
				}
				if (it != shelf.end()) {
					held[i] = *it;
					total[i] += *it;
					shelf.erase(it);
				}
			}
		}
	}
	cout << *max_element(total.begin(), total.end()) << "\n";
	return 0;
}
