// M1812 Rainbow Necklace
// Removing beads never adds colours, so for each right end the best
// necklace of length at most M is the longest one allowed; slide a
// window of size up to M and track its distinct colour count.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> c(N);
    int cmax = 0;
    for (int i = 0; i < N; i++) { cin >> c[i]; cmax = max(cmax, c[i]); }
    vector<int> freq(cmax + 1, 0);
    int distinct = 0, best = 0;
    for (int r = 0; r < N; r++) {
        if (freq[c[r]]++ == 0) distinct++;
        if (r - M >= 0) {
            if (--freq[c[r - M]] == 0) distinct--;
        }
        best = max(best, distinct);
    }
    cout << best << "\n";
    return 0;
}
