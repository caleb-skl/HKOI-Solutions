// M1723 Debug or Rewrite?
// If the set S of debugged problems has size t, the total discount
// from f_A is FA(t) = f_A(0) + ... + f_A(t-1) regardless of which
// problems are in S (the k-th debug always costs f_A(k)), and
// similarly FB(N - t) for rewrites.  Hence
//   total(t) = sum(B) + (sum of the t smallest (A_i - B_i))
//              - FA(t) - FB(N - t),
// and the answer is the minimum over t = 0..N.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> diff(N);
    long long sumB = 0;
    for (int i = 0; i < N; i++) {
        long long A, B;
        cin >> A >> B;
        diff[i] = A - B;
        sumB += B;
    }
    vector<long long> FA(N + 1, 0), FB(N + 1, 0);
    for (int i = 0; i < N; i++) {
        long long x;
        cin >> x;
        FA[i + 1] = FA[i] + x;
    }
    for (int i = 0; i < N; i++) {
        long long x;
        cin >> x;
        FB[i + 1] = FB[i] + x;
    }
    sort(diff.begin(), diff.end());
    vector<long long> pref(N + 1, 0);
    for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + diff[i];
    long long ans = LLONG_MAX;
    for (int t = 0; t <= N; t++) {
        long long total = sumB + pref[t] - FA[t] - FB[N - t];
        ans = min(ans, total);
    }
    cout << ans << "\n";
    return 0;
}
