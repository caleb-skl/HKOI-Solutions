#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<char> fans(N), strips(M);
    for (int i = 0; i < N; i++) {
        string t;
        cin >> t;
        fans[i] = t[0];
    }
    for (int i = 0; i < M; i++) {
        string t;
        cin >> t;
        strips[i] = t[0];
    }
    vector<long long> K(M);
    long long sumK = 0;
    for (int i = 0; i < M; i++) {
        cin >> K[i];
        sumK += K[i];
    }
    bool possible = false;
    if (N <= 1) {
        possible = true; // the single fan plugs into the master socket
    } else if (M > 0) {
        long long LF = count(fans.begin(), fans.end(), 'L');
        long long RF = count(fans.begin(), fans.end(), 'R');
        long long totNonL = 0, totNonR = 0;
        for (char c : strips) {
            if (c != 'L') totNonL++;
            if (c != 'R') totNonR++;
        }
        // Total slots check (independent of which strip is the root):
        // sum over used strips of K_i, minus the (M - 1) plugs of the
        // non-root strips, must fit all fans: sumK - (M - 1) >= N.
        if (sumK - (M - 1) >= N) {
            for (int r = 0; r < M && !possible; r++) {
                long long nonL = totNonL - (strips[r] != 'L' ? 1 : 0);
                long long nonR = totNonR - (strips[r] != 'R' ? 1 : 0);
                if (nonL >= LF - 1 && nonR >= RF - 1) possible = true;
            }
        }
    }
    cout << (possible ? "Possible" : "Impossible") << "\n";
    return 0;
}
