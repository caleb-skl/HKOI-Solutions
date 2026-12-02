// M1830 Lazy Tutor
// A student (bitmask of correctly answered questions) gets
// full marks for a query mask iff (student & query) == query.
// Count students per mask, then a SOS DP over supersets gives,
// for every mask, the number of students whose answers cover
// it; each query is answered in O(1). N <= 19, so 2^N states.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, Q;
    if (!(cin >> N >> M >> Q)) return 0;
    int SZ = 1 << N;
    vector<int> cnt(SZ, 0);
    string s;
    for (int i = 0; i < M; i++) {
        cin >> s;
        int mask = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') mask |= 1 << j;
        cnt[mask]++;
    }
    for (int bit = 0; bit < N; bit++)
        for (int mask = 0; mask < SZ; mask++)
            if (!(mask & (1 << bit))) cnt[mask] += cnt[mask | (1 << bit)];
    for (int i = 0; i < Q; i++) {
        cin >> s;
        int mask = 0;
        for (int j = 0; j < N; j++) if (s[j] == '1') mask |= 1 << j;
        cout << cnt[mask] << "\n";
    }
    return 0;
}
