// M223E Easy Task
// Sorting a length-3 window right-aligns its 1s. Viewed on the
// set of 1-positions, one operation either jumps one token two
// steps right over an empty cell, slides one token one step
// right, or slides two adjacent tokens one step each. If the
// misplaced 1s are at a_1 < ... < a_k (inside the zero region)
// and the misplaced 0s at b_1 < ... < b_k (inside the one
// region), the total displacement needed is EMD = sum (b_i - a_i),
// and with S1 single-slide operations the operation count is
// exactly (EMD + S1) / 2. Jumps and double slides preserve the
// number E of 1s on even positions, while a single slide changes
// it by one; the target has E* ones on even positions, so
// S1 >= |E* - E|, and |E* - E| single slides always suffice
// (both quantities have the same parity as EMD). The answer is
// therefore (EMD + |E* - E|) / 2. (Verified against exhaustive
// BFS for all binary strings of length up to 12.)
// For N < 3 no operation exists; the only unsorted string is
// "10", for which the statement gives no output — we print -1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string s;
    cin >> s;
    if (N < 3) {
        bool sorted = (N <= 1) || (s[0] <= s[1]);
        cout << (sorted ? 0 : -1) << "\n";
        return 0;
    }
    long long Z = 0;
    for (char c : s) if (c == '0') Z++;
    vector<long long> a, b;
    for (long long i = 0; i < Z; i++) if (s[i] == '1') a.push_back(i);
    for (long long j = Z; j < N; j++) if (s[j] == '0') b.push_back(j);
    long long emd = 0;
    for (size_t i = 0; i < a.size(); i++) emd += b[i] - a[i];
    long long E = 0;
    for (long long i = 0; i < N; i += 2) if (s[i] == '1') E++;
    long long Es = 0;
    for (long long j = Z; j < N; j++) if (j % 2 == 0) Es++;
    long long ans = (emd + llabs(Es - E)) / 2;
    cout << ans << "\n";
    return 0;
}
