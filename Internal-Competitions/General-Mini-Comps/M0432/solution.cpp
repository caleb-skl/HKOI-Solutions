// M0432 Amida de Go IV
// Cows walk south at speed 1, one per track.  At a bridge
// (rung) between adjacent tracks at height B, a cow waits
// for the cow on the other track; when both are present they
// cross (1 second for the 1-unit gap) and swap tracks.
// A cow's arrival at height h is h + d, where d is its
// accumulated delay (waiting + crossing time), because it
// moves at speed 1 whenever it is not delayed.  Processing
// the rungs in increasing B: the cows currently on the two
// tracks have delays dx, dy; they meet at B + max(dx, dy),
// cross, and both leave with delay max(dx, dy) + 1 on the
// swapped tracks.  Every cow finishes at L + d; print the
// maximum.  O(N + M) after the (already sorted) input.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    long long L;
    if (!(cin >> N >> L >> M)) return 0;
    vector<int> trackCow(N + 2);
    vector<long long> delay(N + 1, 0); // per cow
    for (int i = 1; i <= N; i++) trackCow[i] = i;
    vector<pair<long long, int>> rungs;
    rungs.reserve(M);
    for (int i = 0; i < M; i++) {
        int A;
        long long B;
        cin >> A >> B;
        rungs.push_back({B, A});
    }
    stable_sort(rungs.begin(), rungs.end());
    for (auto& [B, A] : rungs) {
        int x = trackCow[A], y = trackCow[A + 1];
        long long d = max(delay[x], delay[y]) + 1;
        delay[x] = delay[y] = d;
        trackCow[A] = y;
        trackCow[A + 1] = x;
    }
    long long mx = 0;
    for (int i = 1; i <= N; i++) mx = max(mx, delay[i]);
    cout << (L + mx) << "\n";
    return 0;
}
