#include <bits/stdc++.h>
using namespace std;

// PC2511: an even split exists iff N divides R + B, giving
// k = (R + B) / N candies per person. A single-colour split
// needs x people taking k reds each and the rest k blues
// each, i.e. R = x * k for some x, i.e. k divides R (the
// blue side then works out automatically). Otherwise any
// even split must mix colours for somebody.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, R, B;
    if (!(cin >> N >> R >> B)) return 0;
    long long T = R + B;
    if (T % N != 0) {
        cout << "Impossible\n";
        return 0;
    }
    long long k = T / N;
    if (k > 0 && R % k == 0) cout << "Possible: Same colours\n";
    else cout << "Possible: Mixed colours\n";
    return 0;
}
