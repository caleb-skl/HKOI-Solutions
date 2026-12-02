// PL16L Textbook Game
// For each distinct face count: win/draw/loss
// probabilities come from the sorted frequency table —
// less = # spreads with smaller F, eq = frequency,
// greater = N - less - eq; divide by N.
#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int N;
	if (!(cin >> N)) return 0;
	vector<int> F(N);
	for (int i = 0; i < N; i++) cin >> F[i];
	vector<int> sorted = F;
	sort(sorted.begin(), sorted.end());
	cout.setf(ios::fixed);
	cout << setprecision(10);
	for (int i = 0; i < N; i++) {
		auto range = equal_range(sorted.begin(), sorted.end(), F[i]);
		double less = range.first - sorted.begin();
		double eq = range.second - range.first;
		double greater = N - less - eq;
		cout << greater / N << ' ' << eq / N << ' ' << less / N << "\n";
	}
	return 0;
}
