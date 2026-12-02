#include <bits/stdc++.h>
using namespace std;

// NP1423: integer roots of a_0 + a_1 x + ... + a_n x^n = 0
// in [1, m], where the coefficients are decimal strings
// with up to 10001 digits. Two stages:
// 1. Filter modulo a prime p = 999999937 (fits 64-bit
//    multiplication): reduce each coefficient mod p from
//    its decimal string, then Horner-evaluate at every
//    x in [1, m]. A true root always survives; a non-root
//    survives with probability about n / p.
// 2. Verify each survivor exactly with hand-rolled signed
//    big integers (base 1e9 limbs): Horner with
//    multiply-by-small (x <= 1e6) and signed addition.

struct Big {
    int sign = 0;                 // -1, 0, +1
    vector<uint32_t> d;           // little-endian, base 1e9
    void trim() {
        while (!d.empty() && d.back() == 0) d.pop_back();
        if (d.empty()) sign = 0;
    }
};

Big parseBig(const string& s) {
    Big b;
    size_t i = 0;
    int sg = 1;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) {
        if (s[i] == '-') sg = -1;
        i++;
    }
    // take 9 digits at a time from the right
    for (int end = (int)s.size(); end > (int)i;) {
        int start = max((int)i, end - 9);
        uint32_t limb = (uint32_t)stoul(s.substr(start, end - start));
        b.d.push_back(limb);
        end = start;
    }
    b.sign = sg;
    b.trim();
    return b;
}

// compare magnitudes: -1, 0, 1
int cmpMag(const Big& a, const Big& b) {
    if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
    for (int i = (int)a.d.size() - 1; i >= 0; i--) {
        if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
    }
    return 0;
}

Big addMag(const Big& a, const Big& b, int sign) {
    Big r;
    r.sign = sign;
    r.d.assign(max(a.d.size(), b.d.size()) + 1, 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < r.d.size(); i++) {
        uint64_t cur = carry;
        if (i < a.d.size()) cur += a.d[i];
        if (i < b.d.size()) cur += b.d[i];
        r.d[i] = (uint32_t)(cur % 1000000000ULL);
        carry = cur / 1000000000ULL;
    }
    r.trim();
    return r;
}

// |a| - |b|, requires |a| >= |b|
Big subMag(const Big& a, const Big& b, int sign) {
    Big r;
    r.sign = sign;
    r.d.assign(a.d.size(), 0);
    int64_t borrow = 0;
    for (size_t i = 0; i < a.d.size(); i++) {
        int64_t cur = (int64_t)a.d[i] - borrow - (i < b.d.size() ? (int64_t)b.d[i] : 0);
        if (cur < 0) { cur += 1000000000LL; borrow = 1; }
        else borrow = 0;
        r.d[i] = (uint32_t)cur;
    }
    r.trim();
    return r;
}

Big addBig(const Big& a, const Big& b) {
    if (a.sign == 0) return b;
    if (b.sign == 0) return a;
    if (a.sign == b.sign) return addMag(a, b, a.sign);
    int c = cmpMag(a, b);
    if (c == 0) return Big();
    if (c > 0) return subMag(a, b, a.sign);
    return subMag(b, a, b.sign);
}

// multiply by a small positive integer (<= 1e6)
Big mulSmall(const Big& a, uint32_t k) {
    if (a.sign == 0 || k == 0) return Big();
    Big r;
    r.sign = a.sign;
    r.d.assign(a.d.size() + 1, 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < a.d.size(); i++) {
        uint64_t cur = (uint64_t)a.d[i] * k + carry;
        r.d[i] = (uint32_t)(cur % 1000000000ULL);
        carry = cur / 1000000000ULL;
    }
    r.d[a.d.size()] = (uint32_t)carry;
    r.trim();
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("equation.in", "r", stdin)) return 0;
    if (!freopen("equation.out", "w", stdout)) return 0;
    int n;
    long long m;
    if (!(cin >> n >> m)) return 0;
    vector<string> astr(n + 1);
    for (int i = 0; i <= n; i++) cin >> astr[i];
    const long long P = 999999937LL;
    vector<long long> amod(n + 1);
    for (int i = 0; i <= n; i++) {
        const string& s = astr[i];
        size_t j = 0;
        bool neg = false;
        if (j < s.size() && (s[j] == '-' || s[j] == '+')) { neg = s[j] == '-'; j++; }
        long long v = 0;
        for (; j < s.size(); j++) v = (v * 10 + (s[j] - '0')) % P;
        amod[i] = neg ? (P - v) % P : v;
    }
    vector<int> candidates;
    for (long long x = 1; x <= m; x++) {
        long long xm = x % P;
        long long val = 0;
        for (int i = n; i >= 0; i--) val = (val * xm + amod[i]) % P;
        if (val == 0) candidates.push_back((int)x);
    }
    vector<Big> abig(n + 1);
    for (int i = 0; i <= n; i++) abig[i] = parseBig(astr[i]);
    vector<int> roots;
    for (int x : candidates) {
        Big acc;  // 0
        for (int i = n; i >= 0; i--) {
            acc = mulSmall(acc, (uint32_t)x);
            acc = addBig(acc, abig[i]);
        }
        if (acc.sign == 0) roots.push_back(x);
    }
    cout << roots.size() << "\n";
    for (int r : roots) cout << r << "\n";
    return 0;
}
