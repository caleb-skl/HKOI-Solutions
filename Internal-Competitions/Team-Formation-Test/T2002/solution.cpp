#include <bits/stdc++.h>
using namespace std;
long long inversions(const vector<int>& s) {
    int n = (int)s.size();
    vector<int> bit(n + 1, 0);
    long long inv = 0;
    for (int i = n - 1; i >= 0; i--) {
        int v = s[i] + 1, sum = 0;
        for (int x = v - 1; x > 0; x -= x & -x) sum += bit[x];
        inv += sum;
        for (int x = v; x <= n; x += x & -x) bit[x]++;
    }
    return inv;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    // target: peaks at 0-based positions 0,2,4,...,2K-2 holding the K largest values;
    // all other positions hold the remaining values in decreasing order.
    vector<int> vals(A.begin(), A.end());
    sort(vals.rbegin(), vals.rend());
    vector<int> T(N, -1);
    vector<char> isPeak(N, 0);
    for (int i = 0; i < K; i++) { T[2 * i] = vals[i]; isPeak[2 * i] = 1; }
    int idx = K;
    for (int i = 0; i < N; i++) if (!isPeak[i]) T[i] = vals[idx++];
    // choose between T and its reverse: d(A,T) + d(A,rev(T)) = N(N-1)/2 exactly,
    // so the smaller is <= floor(N(N-1)/4) -- the 100% threshold.
    vector<int> posInA(N + 1);
    for (int i = 0; i < N; i++) posInA[A[i]] = i;
    auto distOf = [&](const vector<int>& Tg) {
        vector<int> s(N);
        for (int i = 0; i < N; i++) s[i] = posInA[Tg[i]];
        return inversions(s);
    };
    vector<int> revT(T.rbegin(), T.rend());
    vector<int> target = (distOf(revT) < distOf(T)) ? revT : T;
    // realise the transformation by bubbling each wanted element into place
    vector<int> cur = A;
    vector<int> pos(N + 1);
    for (int i = 0; i < N; i++) pos[cur[i]] = i;
    vector<int> swaps;
    for (int i = 0; i < N; i++) {
        int want = target[i];
        int j = pos[want];
        while (j > i) {
            int other = cur[j - 1];
            swap(cur[j - 1], cur[j]);
            pos[other] = j; pos[want] = j - 1;
            swaps.push_back(j); // button j (1-based) swaps positions j and j+1
            j--;
        }
    }
    cout << swaps.size() << "\n";
    for (size_t i = 0; i < swaps.size(); i++) {
        if (i) cout << ' ';
        cout << swaps[i];
    }
    if (!swaps.empty()) cout << "\n";
    return 0;
}
