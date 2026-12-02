// M2601 Love Color
// Each criterion restricts every channel to the interval
// between its two given values; a colour satisfies all
// criteria iff each channel lies in the intersection of all
// the intervals.  The answer is the product of the three
// intersection sizes (0 if any intersection is empty).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    int lo[3] = {0, 0, 0}, hi[3] = {255, 255, 255};
    for (int i = 0; i < N; i++) {
        int a[3], b[3];
        cin >> a[0] >> a[1] >> a[2] >> b[0] >> b[1] >> b[2];
        for (int c = 0; c < 3; c++) {
            lo[c] = max(lo[c], min(a[c], b[c]));
            hi[c] = min(hi[c], max(a[c], b[c]));
        }
    }
    long long ans = 1;
    for (int c = 0; c < 3; c++) ans *= max(0, hi[c] - lo[c] + 1);
    cout << ans << "\n";
    return 0;
}
