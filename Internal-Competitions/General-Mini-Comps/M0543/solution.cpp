// M0543 Infinite Race
// Two racers bounce on [0, L].  Unfolding the reflections,
// they meet at time x > 0 iff (u+v)x is an odd multiple of L
// (family 1) or |u-v|x is an odd multiple of L (family 2).
// A meeting at an end satisfies both families and would be
// counted twice; those are exactly the times x that are
// multiples of L / gcd(u, v) with (ux + vx)/L odd, counted
// in closed form.  Meetings at exactly time t are counted
// ("within t time units").  All arithmetic is exact integer
// arithmetic (__int128 for the products).
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;

static long long llgcd(long long a, long long b) {
    return std::gcd(a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long L, u, v, t;
    if (!(cin >> L >> u >> v >> t)) return 0;
    // family counts: odd multiples of L up to S are (S/L + 1) / 2
    i128 S1 = (i128)(u + v) * t;
    long long q1 = (long long)(S1 / L);
    long long fam1 = (q1 + 1) / 2;
    long long duv = llabs(u - v);
    i128 S2 = (i128)duv * t;
    long long q2 = (long long)(S2 / L);
    long long fam2 = (q2 + 1) / 2;
    // double-counted end meetings: x with L | ux and L | vx
    // are exactly the multiples of L / gcd(u, v); at the s-th
    // such time (ux + vx)/L = s * (u + v) / gcd(u, v), so they
    // are meetings iff that is odd.
    long long both = 0;
    long long g = llgcd(u, v); // > 0 since u + v > 0
    long long smax = (long long)((i128)t * g / L);
    long long c = (u + v) / g;
    if (c % 2 == 1) both = (smax + 1) / 2;
    cout << fam1 + fam2 - both << "\n";
    return 0;
}
