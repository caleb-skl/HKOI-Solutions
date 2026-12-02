// M1712 Subsequence Product
// Count subsequences (by index subset) whose product is exactly M.
// Any element of such a subsequence divides M, so run a subset DP
// over the divisors of M: dp[d] = number of subsequences with
// product d, seeded dp[1] = 1 (the empty subsequence; the statement
// does not exclude it, which matters only when M = 1).  No modulus
// is given and the count can have tens of thousands of digits, so
// dp entries are arbitrary-precision (a minimal base-1e9 unsigned
// integer supporting addition and printing; boost is unavailable).
#include <bits/stdc++.h>
using namespace std;

struct BigUint {
    // little-endian base-1e9 limbs; empty vector == 0
    vector<uint32_t> w;
    BigUint() {}
    BigUint(uint32_t v) { if (v) w.push_back(v); }
    BigUint& operator+=(const BigUint& o) {
        if (o.w.empty()) return *this;
        if (w.size() < o.w.size()) w.resize(o.w.size(), 0);
        uint64_t carry = 0;
        for (size_t i = 0; i < o.w.size(); i++) {
            uint64_t cur = (uint64_t)w[i] + o.w[i] + carry;
            w[i] = uint32_t(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        for (size_t i = o.w.size(); carry && i < w.size(); i++) {
            uint64_t cur = (uint64_t)w[i] + carry;
            w[i] = uint32_t(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        if (carry) w.push_back(uint32_t(carry));
        return *this;
    }
    string toString() const {
        if (w.empty()) return "0";
        string s = to_string(w.back());
        char buf[16];
        for (int i = (int)w.size() - 2; i >= 0; i--) {
            snprintf(buf, sizeof(buf), "%09u", w[i]);
            s += buf;
        }
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    vector<long long> divisors;
    for (long long d = 1; d * d <= M; d++) {
        if (M % d == 0) {
            divisors.push_back(d);
            if (d * d != M) divisors.push_back(M / d);
        }
    }
    sort(divisors.begin(), divisors.end()); // ascending
    unordered_map<long long, int> idx;
    idx.reserve(divisors.size() * 2);
    for (int i = 0; i < (int)divisors.size(); i++) idx[divisors[i]] = i;
    int D = divisors.size();
    vector<BigUint> dp(D);
    dp[idx[1]] = BigUint(1);
    vector<int> mult; // indices of divisors divisible by a, descending
    for (long long a : A) {
        if (a == 0 || M % a != 0) continue;
        // Descending order: d / a < d is read before it can be
        // overwritten in this pass.  For a == 1 the term is dp[d]
        // itself, doubling it -- correct, as each index is visited
        // exactly once per element.
        mult.clear();
        for (int i = D - 1; i >= 0; i--) {
            if (divisors[i] % a == 0) mult.push_back(i);
        }
        for (int i : mult) {
            dp[i] += dp[idx[divisors[i] / a]];
        }
    }
    cout << dp[idx[M]].toString() << "\n";
    return 0;
}
