// M1323 Fibonacci Sequence
// Every sequence with F_{k+2} = F_{k+1} + F_k satisfies
//   F_k = f_{k-1} F_0 + f_k F_1   for all integers k,
// where f is the standard Fibonacci sequence (f_0 = 0, f_1 = 1,
// extended to negative indices by f_{-t} = (-1)^{t+1} f_t); both
// sides obey the same recurrence in k and agree at k = 0, 1.
// Given F_i and F_j (i != j), Cramer's rule on the 2x2 system gives
//   F_n = (P * F_i + Q * F_j) / D,
//   P = f_{n-1} f_j - f_n f_{j-1},
//   Q = f_{i-1} f_n - f_i f_{n-1},
//   D = f_{i-1} f_j - f_i f_{j-1}   (= +/- f_{j-i}, nonzero).
// Indices reach +/-1000, so f_k has up to ~209 digits: exact big
// integers (base 1e9) are used. The final quotient is small
// (|F_n| <= 2e9 by the constraints), so the division is done by
// binary search on the quotient with big-by-small multiplication.
#include <bits/stdc++.h>
using namespace std;

struct BigInt {
    int sign = 0;                 // -1, 0, +1
    vector<uint32_t> d;           // little-endian base 1e9 magnitude
    BigInt() {}
    BigInt(long long v) { *this = fromLL(v); }
    static BigInt fromLL(long long v) {
        BigInt r;
        if (v == 0) return r;
        r.sign = v < 0 ? -1 : 1;
        uint64_t x = v < 0 ? (uint64_t)(-(v + 1)) + 1 : (uint64_t)v;
        while (x) { r.d.push_back(uint32_t(x % 1000000000ULL)); x /= 1000000000ULL; }
        return r;
    }
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }
    static int cmpMag(const BigInt& a, const BigInt& b) {
        if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
        }
        return 0;
    }
    static BigInt addMag(const BigInt& a, const BigInt& b, int sgn) {
        BigInt r; r.sign = sgn;
        r.d.assign(max(a.d.size(), b.d.size()) + 1, 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < r.d.size(); i++) {
            uint64_t cur = carry;
            if (i < a.d.size()) cur += a.d[i];
            if (i < b.d.size()) cur += b.d[i];
            r.d[i] = uint32_t(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        r.trim();
        return r;
    }
    // requires |a| >= |b|
    static BigInt subMag(const BigInt& a, const BigInt& b, int sgn) {
        BigInt r; r.sign = sgn;
        r.d.assign(a.d.size(), 0);
        int64_t borrow = 0;
        for (size_t i = 0; i < a.d.size(); i++) {
            int64_t cur = (int64_t)a.d[i] - borrow - (i < b.d.size() ? (int64_t)b.d[i] : 0);
            if (cur < 0) { cur += 1000000000LL; borrow = 1; } else borrow = 0;
            r.d[i] = uint32_t(cur);
        }
        r.trim();
        return r;
    }
    BigInt operator+(const BigInt& o) const {
        if (sign == 0) return o;
        if (o.sign == 0) return *this;
        if (sign == o.sign) return addMag(*this, o, sign);
        int c = cmpMag(*this, o);
        if (c == 0) return BigInt();
        if (c > 0) return subMag(*this, o, sign);
        return subMag(o, *this, o.sign);
    }
    BigInt operator-(const BigInt& o) const {
        BigInt neg = o; neg.sign = -neg.sign;
        return *this + neg;
    }
    BigInt operator*(const BigInt& o) const {
        if (sign == 0 || o.sign == 0) return BigInt();
        BigInt r; r.sign = sign * o.sign;
        r.d.assign(d.size() + o.d.size(), 0);
        for (size_t i = 0; i < d.size(); i++) {
            __uint128_t carry = 0;
            for (size_t j = 0; j < o.d.size(); j++) {
                __uint128_t cur = (__uint128_t)d[i] * o.d[j] + r.d[i + j] + carry;
                r.d[i + j] = uint32_t(cur % 1000000000ULL);
                carry = cur / 1000000000ULL;
            }
            size_t k = i + o.d.size();
            while (carry) {
                __uint128_t cur = (__uint128_t)r.d[k] + carry;
                r.d[k] = uint32_t(cur % 1000000000ULL);
                carry = cur / 1000000000ULL;
                k++;
            }
        }
        r.trim();
        return r;
    }
    // magnitude times a small positive factor
    BigInt mulSmall(uint64_t m) const {
        if (sign == 0 || m == 0) return BigInt();
        BigInt r; r.sign = sign;
        r.d.assign(d.size() + 2, 0);
        __uint128_t carry = 0;
        size_t i = 0;
        for (; i < d.size(); i++) {
            __uint128_t cur = (__uint128_t)d[i] * m + carry;
            r.d[i] = uint32_t(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        while (carry) {
            r.d[i] = uint32_t(carry % 1000000000ULL);
            carry /= 1000000000ULL;
            i++;
        }
        r.trim();
        return r;
    }
};

// standard Fibonacci f_k for any integer k (may be negative)
BigInt fibAt(int k, const vector<BigInt>& up) {
    if (k >= 0) return up[k];
    BigInt r = up[-k];
    if ((-k) % 2 == 0) r.sign = -r.sign; // f_{-t} = (-1)^{t+1} f_t
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long i, Fi, j, Fj, n;
    if (!(cin >> i >> Fi >> j >> Fj >> n)) return 0;
    int maxAbs = (int)max({llabs(i), llabs(j), llabs(n)}) + 2;
    vector<BigInt> up(maxAbs + 1);
    up[0] = BigInt(0);
    if (maxAbs >= 1) up[1] = BigInt(1);
    for (int k = 2; k <= maxAbs; k++) up[k] = up[k - 1] + up[k - 2];
    auto F = [&](long long k) { return fibAt((int)k, up); };
    BigInt P = F(n - 1) * F(j) - F(n) * F(j - 1);
    BigInt Q = F(i - 1) * F(n) - F(i) * F(n - 1);
    BigInt D = F(i - 1) * F(j) - F(i) * F(j - 1);
    // num = P * Fi + Q * Fj  (Fi, Fj are small)
    auto term = [&](const BigInt& c, long long v) {
        if (c.sign == 0 || v == 0) return BigInt();
        BigInt r = c.mulSmall((uint64_t)llabs(v));
        if (v < 0) r.sign = -r.sign;
        return r;
    };
    BigInt num = term(P, Fi) + term(Q, Fj);
    if (num.sign == 0) {
        cout << 0 << "\n";
        return 0;
    }
    // quotient q = num / D, exact; |q| fits in int64. Binary search
    // on |q| using |num| vs q * |D|.
    BigInt absNum = num; absNum.sign = 1;
    BigInt absD = D; absD.sign = 1;
    uint64_t lo = 0, hi = (uint64_t)4e12; // safely above any |F_n|
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        BigInt prod = absD.mulSmall(mid);
        if (BigInt::cmpMag(prod, absNum) <= 0) lo = mid;
        else hi = mid - 1;
    }
    long long q = (long long)lo;
    if (num.sign * D.sign < 0) q = -q;
    cout << q << "\n";
    return 0;
}
