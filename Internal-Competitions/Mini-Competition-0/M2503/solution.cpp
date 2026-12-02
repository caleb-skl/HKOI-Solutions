// M2503 Valentine's Preparation
// Query (D, C): max over jackets j of B_j - |D - (C + W_j)|.
// With t = D - C this is max_j (B_j - |t - W_j|): the upper
// envelope of tent functions.  Split at t: jackets with
// W_j <= t contribute (B_j + W_j) - t, the rest contribute
// (B_j - W_j) + t.  Sort by W, precompute prefix maxima of
// B + W and suffix maxima of B - W, answer each query with
// one binary search.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long, long long>> j(N); // (W, B)
    for (int i = 0; i < N; i++) cin >> j[i].second >> j[i].first;
    sort(j.begin(), j.end());
    vector<long long> W(N), pref(N), suff(N);
    for (int i = 0; i < N; i++) {
        W[i] = j[i].first;
        long long bw = j[i].second + j[i].first;
        pref[i] = i ? max(pref[i - 1], bw) : bw;
    }
    for (int i = N - 1; i >= 0; i--) {
        long long bw = j[i].second - j[i].first;
        suff[i] = bw;
        if (i + 1 < N) suff[i] = max(suff[i], suff[i + 1]);
    }
    int Q;
    cin >> Q;
    while (Q--) {
        long long D, C;
        cin >> D >> C;
        long long t = D - C;
        long long ans = LLONG_MIN / 4;
        int idx = upper_bound(W.begin(), W.end(), t) - W.begin(); // first W > t
        if (idx > 0) ans = max(ans, pref[idx - 1] - t);
        if (idx < N) ans = max(ans, suff[idx] + t);
        cout << ans << "\n";
    }
    return 0;
}
