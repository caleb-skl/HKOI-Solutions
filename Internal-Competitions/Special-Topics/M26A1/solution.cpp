// M26A1 Create a Maze
// Construct an n x m maze whose number of down/right paths
// from (1,1) to (n,m) is exactly T (T <= 1e18).
// Diagonal band: locking the down door (i, i+2) -> (i+1, i+2)
// and the right door (i+2, i) -> (i+2, i+1) for all i forces
// the band cells u_i = (i, i+1) and l_i = (i+1, i) to equal
// the diagonal d_i = (i, i), hence d_{i+1} = 2 * d_i, i.e.
// d_i = 2^{i-1}.
// For a power of two, the band alone on a (p+1) x (p+1) grid
// gives T = 2^p at the corner. In general (62 x 62 grid),
// each set bit p opens a corridor along row p+1: the band
// value 2^p travels right (all doors from above locked) to
// the last column, which accumulates exactly the selected
// powers; rows without a corridor have their door into the
// last column locked. Total locks stay below 2500.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long B, T;
    if (!(cin >> B)) return 0;
    cin >> T;
    vector<array<long long,4>> locks;
    auto lockDown = [&](long long r, long long c) {  // (r,c) -> (r+1,c)
        locks.push_back({r, c, r + 1, c});
    };
    auto lockRight = [&](long long r, long long c) { // (r,c) -> (r,c+1)
        locks.push_back({r, c, r, c + 1});
    };
    long long n, m;
    if ((T & (T - 1)) == 0) {                        // power of two
        int p = 63 - __builtin_clzll(T);             // T = 2^p
        n = m = p + 1;
        if (n == 1) { cout << "1 1\n0\n"; return 0; }
        for (long long i = 1; i <= p - 1; i++) {
            lockDown(i, i + 2);
            lockRight(i + 2, i);
        }
    } else {
        n = m = 62;
        for (long long i = 1; i <= 59; i++) {
            lockDown(i, i + 2);
            lockRight(i + 2, i);
        }
        vector<bool> corridor(63, false);
        for (int p = 0; p < 60; p++) if (T & (1LL << p)) corridor[p + 1] = true;
        for (long long r = 1; r <= 62; r++) {
            if (corridor[r]) {
                if (r >= 2) for (long long j = r + 2; j <= 61; j++) lockDown(r - 1, j);
            } else {
                lockRight(r, 61);                    // keep garbage out of column 62
            }
        }
    }
    cout << n << ' ' << m << "\n" << locks.size() << "\n";
    for (auto& L : locks) cout << L[0] << ' ' << L[1] << ' ' << L[2] << ' ' << L[3] << "\n";
    return 0;
}
