// M2301 Staggered Dinner
// Extend each interval (containment), keep the first start
// and the last end fixed, keep the order non-overlapping,
// and maximise the shortest length.  Binary search the
// length L; feasibility is a forward greedy: start each
// wave as early as possible and end it as early as the
// rules allow (b_i = max(T_i, a_i + L), a_{i+1} = b_i),
// which never hurts later waves.  Feasible iff every
// a_i <= S_i and the last end can be exactly T_N (extend
// it if the greedy ends it earlier).
#include <bits/stdc++.h>
using namespace std;

int parseTime(const string& s) { // "HH:MM"
    return stoi(s.substr(0, 2)) * 60 + stoi(s.substr(3, 2));
}
string fmtTime(int m) {
    char buf[8];
    snprintf(buf, sizeof buf, "%02d:%02d", m / 60, m % 60);
    return buf;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> S(N), T(N);
    for (int i = 0; i < N; i++) {
        string a, dash, b;
        cin >> a >> dash >> b;
        S[i] = parseTime(a);
        T[i] = parseTime(b);
    }
    vector<int> A(N), Bv(N);
    // feasibility + construction in one forward pass
    function<bool(int, vector<int>&, vector<int>&)> solve = [&](int L, vector<int>& outA, vector<int>& outB) {
        outA.assign(N, 0); outB.assign(N, 0);
        int a = S[0];
        for (int i = 0; i < N; i++) {
            if (a > S[i]) return false;
            int b = max(T[i], a + L);
            if (i == N - 1) {
                if (b > T[i]) return false; // cannot shrink the fixed end
                b = T[i];
            }
            outA[i] = a; outB[i] = b;
            a = b;
        }
        return true;
    };
    vector<int> tmpA, tmpB;
    int lo = 0, hi = 24 * 60; // feasible L in [lo, hi)
    while (lo + 1 < hi) {
        int mid = (lo + hi) / 2;
        if (solve(mid, tmpA, tmpB)) lo = mid;
        else hi = mid;
    }
    vector<int> ansA, ansB;
    solve(lo, ansA, ansB);
    for (int i = 0; i < N; i++) {
        cout << fmtTime(ansA[i]) << " - " << fmtTime(ansB[i]) << "\n";
    }
    return 0;
}
