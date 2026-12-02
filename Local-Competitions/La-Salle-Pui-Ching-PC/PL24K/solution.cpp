#include <bits/stdc++.h>
using namespace std;

// PL24K: winner-takes-all per state; total the electoral votes.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long koala = 0, trunk = 0;
    for (int i = 0; i < N; i++) {
        long long E, K, T;
        cin >> E >> K >> T;
        if (K > T) koala += E;
        else trunk += E;
    }
    cout << (koala > trunk ? "Koala" : "Trunk") << "\n";
    return 0;
}
