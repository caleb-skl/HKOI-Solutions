// J054 Competition: maximise the number of rounds won by
// assigning our students to the fixed opposing order. Greedy:
// consider opponents in increasing score and always spend the
// smallest of our scores that still beats them (a multiset of
// our scores; for each opponent in ascending order, take the
// lower_bound successor if it exists).
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	multiset<int> ours;
	for (int i = 0; i < N; i++) {
		int a;
		cin >> a;
		ours.insert(a);
	}
	vector<int> B(N);
	for (int i = 0; i < N; i++) cin >> B[i];
	sort(B.begin(), B.end());
	int wins = 0;
	for (int b : B) {
		auto it = ours.upper_bound(b);
		if (it != ours.end()) {
			wins++;
			ours.erase(it);
		}
	}
	cout << wins << "\n";
	return 0;
}
