#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long mx = 0, below = 0;
    for (int i = 0; i < N; i++) {
        long long v;
        cin >> v;
        if (v > mx) {
            below = mx;
            mx = v;
        } else if (v < mx) {
            below = max(below, v);
        }
    }
    cout << below << "\n";
    return 0;
}
