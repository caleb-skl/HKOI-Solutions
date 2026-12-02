// M0632 Machine Scheduling
// Minimise sum W_j * F_j on a single machine: Smith's rule --
// order jobs by increasing ratio T_j / W_j (equivalently,
// j before k iff T_j * W_k <= T_k * W_j).  N <= 200 and
// T, W <= 200 keep the total well inside 64-bit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long, long long>> jobs(N); // (T, W)
    for (int i = 0; i < N; i++) cin >> jobs[i].first >> jobs[i].second;
    sort(jobs.begin(), jobs.end(), [](const auto& a, const auto& b) {
        return a.first * b.second < b.first * a.second;
    });
    long long t = 0, ans = 0;
    for (auto& j : jobs) {
        t += j.first;
        ans += j.second * t;
    }
    cout << ans << "\n";
    return 0;
}
