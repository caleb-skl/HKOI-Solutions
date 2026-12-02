// M1721 Bus Fare II
// Fare for riding i -> j is sqrt(P_j - P_i), P = prefix distances,
// a concave function of trip length.  For two trips with
// i < i', j < j', the crossed pairing (i -> j', i' -> j) and the
// uncrossed pairing (i -> j, i' -> j') have the same total length,
// and concavity gives crossed <= uncrossed.  Hence the maximum
// total fare is attained by the FIFO (queue) matching and the
// minimum by the LIFO (stack) matching.  Both are simulated with
// aggregated (stop, count) batches in O(N); at each stop passengers
// alight before new ones board.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long double> P(N + 1, 0); // P[x] = distance from stop 1 to stop x
    for (int i = 1; i < N; i++) {
        long long d;
        cin >> d;
        P[i + 1] = P[i] + (long double)d;
    }
    vector<long long> a(N + 1), b(N + 1);
    for (int i = 1; i <= N; i++) cin >> a[i];
    for (int i = 1; i <= N; i++) cin >> b[i];

    // FIFO (maximum)
    long double mx = 0;
    {
        deque<pair<int, long long>> q; // (boarding stop, count)
        for (int j = 1; j <= N; j++) {
            long long off = b[j];
            while (off > 0) {
                auto& fr = q.front();
                long long take = min(off, fr.second);
                mx += (long double)take * sqrt(P[j] - P[fr.first]);
                fr.second -= take;
                off -= take;
                if (fr.second == 0) q.pop_front();
            }
            if (a[j] > 0) q.push_back({j, a[j]});
        }
    }
    // LIFO (minimum)
    long double mn = 0;
    {
        vector<pair<int, long long>> st; // stack of (boarding stop, count)
        for (int j = 1; j <= N; j++) {
            long long off = b[j];
            while (off > 0) {
                auto& tp = st.back();
                long long take = min(off, tp.second);
                mn += (long double)take * sqrt(P[j] - P[tp.first]);
                tp.second -= take;
                off -= take;
                if (tp.second == 0) st.pop_back();
            }
            if (a[j] > 0) st.push_back({j, a[j]});
        }
    }
    cout.setf(ios::fixed);
    cout << setprecision(10) << (double)mn << ' ' << (double)mx << "\n";
    return 0;
}
