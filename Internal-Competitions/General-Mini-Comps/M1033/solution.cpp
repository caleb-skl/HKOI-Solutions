// M1033 Simple Game
// Cell j is toggled once for each divisor of j, so it ends
// unlocked iff j has an odd number of divisors, i.e. iff j is a
// perfect square.  The answer is floor(sqrt(n)).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    if (!(cin >> n)) return 0;
    long long r = sqrt((long double)n);
    while ((r + 1) * (r + 1) <= n) r++;
    while (r * r > n) r--;
    cout << r << "\n";
    return 0;
}
