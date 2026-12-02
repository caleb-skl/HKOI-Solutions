#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long F;
    if (!(cin >> N >> F)) return 0;
    vector<int> P(N);
    for (int i = 0; i < N; i++) cin >> P[i];
    vector<int> home(N + 1);
    for (int i = 0; i < N; i++) home[P[i]] = i + 1; // 1-indexed home position

    auto waiting = [&](int i) { return 10LL * i - 5; }; // i is 1-indexed
    function<int(long long)> dispatch = [&](long long x) {
        int best = 1;
        long long bd = llabs(x - waiting(1));
        for (int i = 2; i <= N; i++) {
            long long d = llabs(x - waiting(i));
            if (d < bd) { bd = d; best = i; }
        }
        return best;
    };

    vector<int> A(N);
    iota(A.begin(), A.end(), 1);
    long long x = F;
    vector<long long> rides;

    // One ride that inserts the dispatched lift at position p (1-indexed)
    // and leaves Leo on a floor whose dispatch index is jNext.
    auto ride_pp = [&](int p, int jNext) {
        int j = dispatch(x);
        int k;
        int part; // 0 = lower part of the gap, 1 = upper part
        if (p > j) {
            k = p;
            part = (jNext == p) ? 0 : 1;
        } else if (p < j) {
            k = p - 1;
            part = (jNext == p - 1) ? 0 : 1;
        } else {
            if (jNext == j + 1) { k = j; part = 1; }
            else if (jNext == j - 1) { k = j - 1; part = 0; }
            else { k = j; part = 0; }
        }
        long long y;
        if (k == 0) y = 2;
        else if (k == N) y = waiting(N) + 2;
        else if (part == 0) y = waiting(k) + 2;
        else y = waiting(k) + 7;
        int L = A[j - 1];
        A.erase(A.begin() + (j - 1));
        int below = 0;
        for (int i = 1; i <= N; i++)
            if (i != j && waiting(i) < y) below++;
        A.insert(A.begin() + below, L);
        x = y;
        rides.push_back(y);
    };

    // Greedy home-sending: relocate the lift at the dispatch position to
    // its home; the cursor follows it there. When the lift at the cursor
    // is already home, step the cursor toward the nearest misplaced one.
    for (int guard = 0; guard < 200000 && A != P; guard++) {
        int j = dispatch(x);
        int z = A[j - 1];
        if (home[z] != j) {
            ride_pp(home[z], home[z]);
        } else {
            int tgt = -1, bestKey = INT_MAX;
            for (int i = 1; i <= N; i++) {
                if (home[A[i - 1]] != i) {
                    int key = abs(i - j) * (N + 1) + i;
                    if (key < bestKey) { bestKey = key; tgt = i; }
                }
            }
            int step = (tgt > j) ? 1 : -1;
            ride_pp(j, j + step);
        }
    }

    cout << rides.size() << "\n";
    for (size_t i = 0; i < rides.size(); i++) {
        if (i) cout << ' ';
        cout << rides[i];
    }
    if (!rides.empty()) cout << "\n";
    return 0;
}
