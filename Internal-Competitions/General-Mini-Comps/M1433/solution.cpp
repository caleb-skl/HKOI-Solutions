// M1433 Watching Movies
// m people hold 50-dollar bills, n hold 100-dollar bills; a ticket
// costs 50, so a 100-holder can only be served once the office holds
// a 50 for change: in the queue order, at every prefix the number of
// 100s served never exceeds the number of 50s served. The number of
// valid type sequences is the ballot number
//   (m - n + 1) / (m + 1) * C(m + n, n)   (0 if n > m),
// and the people are distinct, giving a factor m! * n!. Since
// C(m+n, n) * m! * n! = (m+n)!, the answer is
//   (m + n)! * (m - n + 1) / (m + 1).
// With m, n <= 50 the result has up to ~158 digits and no modulus is
// given, so it is computed with a small exact big integer (base 1e9).
#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    // little-endian base 1e9 limbs
    vector<uint32_t> d;
    BigInt(uint64_t v = 0) {
        if (v == 0) d.push_back(0);
        while (v > 0) {
            d.push_back(uint32_t(v % 1000000000ULL));
            v /= 1000000000ULL;
        }
    }
    void mulSmall(uint64_t m) {
        __uint128_t carry = 0;
        for (size_t i = 0; i < d.size(); i++) {
            __uint128_t cur = (__uint128_t)d[i] * m + carry;
            d[i] = uint32_t(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        while (carry > 0) {
            d.push_back(uint32_t(carry % 1000000000ULL));
            carry /= 1000000000ULL;
        }
    }
    // exact division by a small integer (remainder must be 0)
    void divSmall(uint64_t m) {
        __uint128_t rem = 0;
        for (int i = (int)d.size() - 1; i >= 0; i--) {
            __uint128_t cur = rem * 1000000000ULL + d[i];
            d[i] = uint32_t(cur / m);
            rem = cur % m;
        }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }
    string toString() const {
        string s = to_string(d.back());
        char buf[16];
        for (int i = (int)d.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09u", d[i]);
            s += buf;
        }
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long m, n;
    int tc = 1;
    while (cin >> m >> n) {
        if (m == 0 && n == 0) break;
        cout << "Test #" << tc++ << ":\n";
        if (n > m) {
            cout << 0 << "\n";
            continue;
        }
        BigInt ans(1);
        for (long long i = 2; i <= m + n; i++) ans.mulSmall((uint64_t)i);
        ans.mulSmall((uint64_t)(m - n + 1));
        ans.divSmall((uint64_t)(m + 1));
        cout << ans.toString() << "\n";
    }
    return 0;
}
