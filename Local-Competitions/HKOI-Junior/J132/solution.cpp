// J132 Queueing: simulate the serve order. Member type from the
// ID: 8 digits starting with '1' = gold, with '0' = ordinary;
// 12 digits = non-member. The front person is served, except:
// a non-member front who has been stalled fewer than 2 times is
// overtaken by a member second, and an ordinary front who has
// never been stalled is overtaken by a gold second -- overtaking
// serves the second person and leaves the front in place with
// one more stall (the reading the samples force). Queries ask
// for the A_i-th person served.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<string> id(N);
	for (int i = 0; i < N; i++) cin >> id[i];
	auto type = [&](int i) {
		if (id[i].size() == 12) return 0;          // non-member
		return id[i][0] == '1' ? 2 : 1;            // gold : ordinary
	};
	vector<int> stalls(N, 0);
	deque<int> q;
	for (int i = 0; i < N; i++) q.push_back(i);
	vector<int> served;
	served.reserve(N);
	while (!q.empty()) {
		int f = q.front();
		if (q.size() >= 2) {
			int s = q[1];
			int tf = type(f), ts = type(s);
			bool stall = (tf == 0 && ts >= 1 && stalls[f] < 2) ||
			             (tf == 1 && ts == 2 && stalls[f] == 0);
			if (stall) {
				stalls[f]++;
				q.pop_front();
				q.pop_front();
				served.push_back(s);
				q.push_front(f);
				continue;
			}
		}
		served.push_back(f);
		q.pop_front();
	}
	int M;
	cin >> M;
	for (int i = 0; i < M; i++) {
		int A;
		cin >> A;
		if (i) cout << ' ';
		cout << id[served[A - 1]];
	}
	cout << "\n";
	return 0;
}
