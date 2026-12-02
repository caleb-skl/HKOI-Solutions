// M0821 A sort of Shell
// Each helper, in the order given, makes ONE pass i = 0, 1, ...
// over the pairs (i, i + K) and swaps whenever a[i] > a[i + K]
// (the array is not fully sorted by a pass -- the sample's
// second case discriminates: this exact rule gives 5 + 3 + 5 =
// 13 swaps there).  Print the total number of swaps.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    vector<int> K(M);
    for (int i = 0; i < M; i++) cin >> K[i];
    long long swaps = 0;
    for (int k : K) {
        if (k <= 0) continue;
        for (int i = 0; i + k < N; i++) {
            if (a[i] > a[i + k]) {
                swap(a[i], a[i + k]);
                swaps++;
            }
        }
    }
    cout << swaps << "\n";
    return 0;
}
