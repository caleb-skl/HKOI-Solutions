// S022 Addition
// Merging two numbers costs their sum; the total cost is the sum
// of all merge results. The minimum is achieved by Huffman's
// greedy: always merge the two smallest current numbers. Two
// queues (sorted input + merged results) give O(N log N) without
// a heap. N = 1 needs no addition: cost 0.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<long long> a(N);
	for (auto &x : a) cin >> x;
	sort(a.begin(), a.end());
	queue<long long> qa, qb;
	for (auto x : a) qa.push(x);
	auto takeMin = [&]() -> long long {
		if (qb.empty() || (!qa.empty() && qa.front() <= qb.front())) {
			long long v = qa.front(); qa.pop(); return v;
		}
		long long v = qb.front(); qb.pop(); return v;
	};
	long long total = 0;
	while (qa.size() + qb.size() > 1) {
		long long s = takeMin() + takeMin();
		total += s;
		qb.push(s);
	}
	cout << total << "\n";
	return 0;
}
