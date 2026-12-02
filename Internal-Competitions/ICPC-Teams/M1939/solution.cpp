// M1939 Deadline Fighter
// Each day has 1440 minutes in total (per the hint and sample
// 1, whose day-1 total is exactly 1440). Day-1 tasks are forced
// to T_i1 = M_i. For a day-2 task, T_i1 can range over
// [max(0, M_i - L_i), min(L_i, M_i)]; these integer intervals
// sum to a contiguous range, so feasibility is an interval
// overlap check between [sum lo, sum hi] and the day-1 slack /
// day-2 capacity requirements, and a greedy fill constructs a
// schedule.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> M(N), D(N), L(N);
    for (int i = 0; i < N; i++) cin >> M[i] >> D[i] >> L[i];
    vector<long long> T1(N, 0), T2(N, 0);
    long long day1 = 0;
    for (int i = 0; i < N; i++) {
        if (D[i] == 1) {
            if (M[i] > L[i]) { cout << "NO\n"; return 0; }
            T1[i] = M[i];
            day1 += M[i];
        }
    }
    if (day1 > 1440) { cout << "NO\n"; return 0; }
    long long cap1 = 1440 - day1;
    long long sumLo = 0, sumHi = 0, sumM = 0;
    vector<long long> lo(N, 0), hi(N, 0);
    for (int i = 0; i < N; i++) {
        if (D[i] != 2) continue;
        lo[i] = max(0LL, M[i] - L[i]);
        hi[i] = min(L[i], M[i]);
        if (lo[i] > hi[i]) { cout << "NO\n"; return 0; }
        sumLo += lo[i];
        sumHi += hi[i];
        sumM += M[i];
    }
    long long need = max(sumLo, sumM - 1440);       // day-2 capacity forces this much onto day 1
    long long allow = min(cap1, sumHi);
    if (need > allow) { cout << "NO\n"; return 0; }
    // Construct: start every day-2 task at lo, then distribute
    // the extra day-1 minutes up to hi until the target is met.
    long long remaining = need - sumLo;
    for (int i = 0; i < N; i++) {
        if (D[i] != 2) continue;
        long long add = min(hi[i] - lo[i], remaining);
        T1[i] = lo[i] + add;
        remaining -= add;
        T2[i] = M[i] - T1[i];
    }
    cout << "YES\n";
    for (int i = 0; i < N; i++) cout << T1[i] << ' ' << T2[i] << "\n";
    return 0;
}
