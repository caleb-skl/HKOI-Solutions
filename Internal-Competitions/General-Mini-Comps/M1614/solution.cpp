// M1614 Stable Set
// A set A of 16-bit values is stable iff 0 and 65535 are in A
// and A is closed under bitwise AND and OR.  Closure tests by
// SOS DP over the 2^16 masks: let g[x] be the OR of all
// members of A that are submasks of x; then x is an OR of
// members iff g[x] == x, so A is OR-closed iff every such x is
// a member.  Dually, let h[x] be the AND of all members that
// are supermasks of x; A is AND-closed iff h[x] == x implies
// x is a member.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    const int SZ = 65536;
    vector<char> inA(SZ, 0);
    for (int i = 0; i < N; i++) {
        int a;
        cin >> a;
        inA[a] = 1;
    }
    if (!inA[0] || !inA[65535]) {
        cout << "NO\n";
        return 0;
    }
    // OR-closure: g[x] = OR of members that are submasks of x
    vector<int> g(SZ), h(SZ);
    for (int x = 0; x < SZ; x++) g[x] = inA[x] ? x : 0;
    for (int b = 0; b < 16; b++)
        for (int x = 0; x < SZ; x++)
            if (x & (1 << b)) g[x] |= g[x ^ (1 << b)];
    for (int x = 0; x < SZ; x++)
        if (g[x] == x && !inA[x]) {
            cout << "NO\n";
            return 0;
        }
    // AND-closure: h[x] = AND of members that are supermasks of x
    for (int x = 0; x < SZ; x++) h[x] = inA[x] ? x : 65535;
    for (int b = 0; b < 16; b++)
        for (int x = 0; x < SZ; x++)
            if (!(x & (1 << b))) h[x] &= h[x | (1 << b)];
    for (int x = 0; x < SZ; x++)
        if (h[x] == x && !inA[x]) {
            cout << "NO\n";
            return 0;
        }
    cout << "YES\n";
    return 0;
}
