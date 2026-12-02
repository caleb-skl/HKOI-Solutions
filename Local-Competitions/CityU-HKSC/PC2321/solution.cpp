#include <bits/stdc++.h>
using namespace std;

// PC2321: the first level that is not a subset sum of the
// weapon powers. Sort ascending and keep the classic
// reachable prefix: if every sum in [0, reach] is
// attainable and the next power exceeds reach + 1, then
// reach + 1 is unattainable; otherwise the power extends
// the reachable interval.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> P(N);
    for (int i = 0; i < N; i++) cin >> P[i];
    sort(P.begin(), P.end());
    long long reach = 0;  // all sums in [0, reach] attainable
    for (long long p : P) {
        if (p > reach + 1) break;
        reach += p;
    }
    cout << reach + 1 << "\n";
    return 0;
}
