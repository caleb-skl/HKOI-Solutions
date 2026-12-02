#include <bits/stdc++.h>
using namespace std;

// NP1322: conditions A and B say exactly that the kept
// sequence strictly alternates up/down, starting with an
// up-step (A: even positions are peaks) or a down-step
// (B: even positions are valleys). So the task is the
// longest strict wiggle subsequence, computed with the
// standard two-state DP: up = best length of a valid kept
// sequence ending at the current plant with a final rise,
// down = same with a final fall; equal heights carry both
// states unchanged.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("flower.in", "r", stdin)) return 0;
    if (!freopen("flower.out", "w", stdout)) return 0;
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> h(n);
    for (int i = 0; i < n; i++) cin >> h[i];
    if (n == 0) { cout << 0 << "\n"; return 0; }
    int up = 1, down = 1;
    for (int i = 1; i < n; i++) {
        if (h[i] > h[i - 1]) up = down + 1;
        else if (h[i] < h[i - 1]) down = up + 1;
    }
    cout << max(up, down) << "\n";
    return 0;
}
