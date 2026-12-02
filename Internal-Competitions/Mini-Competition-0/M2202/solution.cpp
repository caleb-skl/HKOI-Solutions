// M2202 Poodle
// A puddle collected at time t refills at t + 2.  In a walk
// that never stays still, every arrival collects: the
// puddle arrived at was last collected at least 2 seconds
// ago (the previous visit to it is at least 2 steps back),
// and staying is never better than bouncing to a neighbour
// (a bounce collects the neighbour and still returns in 2
// seconds).  Detours and intermediate bounces are dominated
// by travelling monotonically to one adjacent pair and
// bouncing there (exchange argument).  So with prefix sums
// pref, the answer is the max over pairs (i, i+1) of
//   pref[i+1] + ceil((T-i)/2) * a_i + floor((T-i)/2) * a_{i+1}
// (travel 1..i+1 collecting each once, then bounce), also
// covering pure travel when i = T.  For N = 1 the walker
// must stay and collects at times 0, 2, 4, ... .
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long T;
    if (!(cin >> N >> T)) return 0;
    vector<long long> a(N + 2, 0);
    for (int i = 1; i <= N; i++) cin >> a[i];
    if (N == 1) {
        cout << (T / 2 + 1) * a[1] << "\n";
        return 0;
    }
    vector<long long> pref(N + 2, 0);
    for (int i = 1; i <= N; i++) pref[i] = pref[i - 1] + a[i];
    long long ans = 0;
    long long imax = min<long long>(N - 1, T);
    for (long long i = 1; i <= imax; i++) {
        long long rem = T - i; // bounce steps after arriving at i+1 at time i
        long long total = pref[i + 1] + (rem + 1) / 2 * a[i] + rem / 2 * a[i + 1];
        ans = max(ans, total);
    }
    cout << ans << "\n";
    return 0;
}
