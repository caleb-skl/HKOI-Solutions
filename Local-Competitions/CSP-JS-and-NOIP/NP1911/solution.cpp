// NP1911 - Gray Code
// The k-th (0-based) word of the n-bit reflected Gray code is
// g = k ^ (k >> 1), printed as an n-bit binary string. Here
// 0 <= k < 2^n with n <= 64, so k is held in an unsigned __int128
// after decimal parsing (it can reach 2^64 - 1).
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("code.in", "r", stdin)) return 0;
    if (!freopen("code.out", "w", stdout)) return 0;
    long long n;
    string ks;
    if (!(cin >> n >> ks)) return 0;
    unsigned __int128 k = 0;
    for (char c : ks) k = k * 10 + (unsigned)(c - '0');
    unsigned __int128 g = k ^ (k >> 1);
    string out;
    for (long long i = n - 1; i >= 0; i--)
        out.push_back(((g >> (unsigned)i) & 1) ? '1' : '0');
    cout << out << "\n";
    return 0;
}
