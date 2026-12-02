// M1521 HKOI BBQ
// Each fork cooks two foods at a time (one unit of cooking per second to
// each), and a food may be cooked by several forks at once; the cooking
// a food receives from one fork for x seconds counts x towards its T_i.
// Hence: total cooking rate is 2M per second, giving makespan >=
// sum(T) / (2M); and the largest food can gain at most M per second
// (one per fork), giving makespan >= max(T) / M. Both bounds are
// achievable: if max(T) <= sum(T)/2 a pairing of distinct foods exists
// (a non-negative matrix with zero diagonal and row sums T_i) realising
// the first bound; otherwise all other foods pair with the largest one
// and the remainder of the largest food is cooked by all forks at once,
// realising the second. Answer = max(sum/(2M), max/M), rounded to the
// nearest 0.5 (half up).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;
    __int128 sum = 0;
    long long mx = 0;
    for (int i = 0; i < N; i++) {
        long long t; cin >> t;
        sum += t;
        mx = max(mx, t);
    }
    // tau = max(sum, 2*mx) / (2M); round tau to nearest 0.5:
    // r = round(tau * 2) = round( X / M ) with X = max(sum, 2*mx), half up.
    __int128 X = sum > (__int128)2 * mx ? sum : (__int128)2 * mx;
    long long r = (long long)((2 * X + M) / (2 * M));
    cout << (r / 2);
    if (r % 2) cout << ".5";
    cout << "\n";
    return 0;
}
