#include <bits/stdc++.h>
using namespace std;

// Rollercoaster Tycoon: encode a balanced string A of length N (N/2 U's and
// N/2 D's, arbitrary order) as a Dyck word B of length N+20, and decode.
//
// Method: rank/unrank bijection. Rank A among all balanced strings of
// length N (lexicographic, D < U), then take the Dyck word of length N+20
// with the same rank; Bob ranks B and un-ranks the balanced string. There
// are Catalan(N/2 + 10) Dyck words of length N+20 and C(N, N/2) balanced
// strings, and Catalan(m + 10) >= C(2m, m), so the rank always fits.
// Binomials are maintained incrementally (each step updates C(n, k) by one
// small multiplication/division), using a hand-rolled big natural with
// small-operand arithmetic only. The number of paths from height b to 0 in
// n steps that never drop below 0 is, by the reflection principle,
// f[n][b] = C(n, (n+b)/2) - C(n, (n+b)/2 - b - 1).
//
// Complexity is O(N) big-integer operations on O(N)-digit numbers, i.e.
// O(N^2) limb operations: practical for the smaller cases (up to a few
// tens of thousands), too slow for the largest ones.

struct BigNat {
    vector<unsigned int> a; // base 1e9, little-endian; empty == 0
    void trim() {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }
    bool isZero() const { return a.empty(); }
    int cmp(const BigNat& o) const {
        if (a.size() != o.a.size()) return a.size() < o.a.size() ? -1 : 1;
        for (size_t i = a.size(); i-- > 0;)
            if (a[i] != o.a[i]) return a[i] < o.a[i] ? -1 : 1;
        return 0;
    }
    bool operator<(const BigNat& o) const { return cmp(o) < 0; }
    BigNat& operator+=(const BigNat& o) {
        if (a.size() < o.a.size()) a.resize(o.a.size(), 0);
        unsigned long long carry = 0;
        for (size_t i = 0; i < a.size(); i++) {
            unsigned long long cur = carry + a[i] + (i < o.a.size() ? o.a[i] : 0);
            a[i] = (unsigned int)(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        while (carry) {
            a.push_back((unsigned int)(carry % 1000000000ULL));
            carry /= 1000000000ULL;
        }
        return *this;
    }
    BigNat& operator-=(const BigNat& o) { // requires *this >= o
        long long borrow = 0;
        for (size_t i = 0; i < a.size(); i++) {
            long long cur = (long long)a[i] - borrow - (i < o.a.size() ? (long long)o.a[i] : 0);
            if (cur < 0) {
                cur += 1000000000LL;
                borrow = 1;
            } else
                borrow = 0;
            a[i] = (unsigned int)cur;
        }
        trim();
        return *this;
    }
    BigNat& mulSmall(unsigned long long m) {
        if (m == 0) {
            a.clear();
            return *this;
        }
        unsigned long long carry = 0;
        for (size_t i = 0; i < a.size(); i++) {
            unsigned long long cur = (unsigned long long)a[i] * m + carry;
            a[i] = (unsigned int)(cur % 1000000000ULL);
            carry = cur / 1000000000ULL;
        }
        while (carry) {
            a.push_back((unsigned int)(carry % 1000000000ULL));
            carry /= 1000000000ULL;
        }
        return *this;
    }
    BigNat& divSmall(unsigned long long d) { // floor division
        unsigned long long rem = 0;
        for (size_t i = a.size(); i-- > 0;) {
            unsigned long long cur = rem * 1000000000ULL + a[i];
            a[i] = (unsigned int)(cur / d);
            rem = cur % d;
        }
        trim();
        return *this;
    }
    static BigNat one() {
        BigNat x;
        x.a = {1};
        return x;
    }
};

// Tracks the value C(n, k) through small steps of n and k. k = -1 (or any
// out-of-range k) is the zero state.
struct Binom {
    BigNat v;
    long long n = 0, k = -1;
    bool zero = true;
    static BigNat compute(long long n_, long long k_) {
        if (k_ < 0 || k_ > n_) return BigNat();
        if (k_ > n_ - k_) k_ = n_ - k_;
        BigNat x = BigNat::one();
        for (long long i = 1; i <= k_; i++) {
            x.mulSmall((unsigned long long)(n_ - k_ + i));
            x.divSmall((unsigned long long)i);
        }
        return x;
    }
    void set(long long n_, long long k_) {
        n = n_;
        k = k_;
        zero = (k_ < 0 || k_ > n_);
        v = zero ? BigNat() : compute(n_, k_);
    }
    void adjustTo(long long n2, long long k2) {
        if (k2 < 0 || k2 > n2) {
            n = n2;
            k = k2;
            zero = true;
            v = BigNat();
            return;
        }
        if (zero) {
            set(n2, k2);
            return;
        }
        while (k > k2) { // C(n,k-1) = C(n,k) * k / (n-k+1)
            v.mulSmall((unsigned long long)k);
            v.divSmall((unsigned long long)(n - k + 1));
            k--;
        }
        while (n > n2) { // C(n-1,k) = C(n,k) * (n-k) / n
            v.mulSmall((unsigned long long)(n - k));
            v.divSmall((unsigned long long)n);
            n--;
        }
        while (k < k2) { // C(n,k+1) = C(n,k) * (n-k) / (k+1)
            v.mulSmall((unsigned long long)(n - k));
            v.divSmall((unsigned long long)(k + 1));
            k++;
        }
        while (n < n2) { // C(n+1,k) = C(n,k) * (n+1) / (n+1-k)
            v.mulSmall((unsigned long long)(n + 1));
            v.divSmall((unsigned long long)(n + 1 - k));
            n++;
        }
    }
};

// Rank of A among balanced strings of the same length (D before U).
static BigNat rankBalanced(const string& A) {
    long long m = (long long)A.size() / 2;
    long long u = m, d = m;
    BigNat rank; // 0
    Binom V;
    V.set(u + d - 1, u - 1); // C(N-1, m-1): completions with U next
    for (char c : A) {
        if (c == 'D') {
            if (u >= 1) rank += V.v;
            d--;
        } else {
            u--;
        }
        if (u >= 1 && u + d >= 1) V.adjustTo(u + d - 1, u - 1);
    }
    return rank;
}

static string unrankBalanced(long long N, BigNat r) {
    long long m = N / 2;
    long long u = m, d = m;
    string out;
    out.reserve(N);
    Binom V;
    V.set(u + d - 1, u - 1);
    while (u + d > 0) {
        if (u == 0) {
            out.push_back('D');
            d--;
        } else if (d == 0) {
            out.push_back('U');
            u--;
        } else if (r < V.v) {
            out.push_back('U');
            u--;
            if (u >= 1) V.adjustTo(u + d - 1, u - 1);
        } else {
            r -= V.v;
            out.push_back('D');
            d--;
            V.adjustTo(u + d - 1, u - 1);
        }
    }
    return out;
}

// Trackers for f[n][b] = t1 - t2 with t1 = C(n, (n+b)/2),
// t2 = C(n, (n+b)/2 - b - 1).
struct DyckState {
    Binom t1, t2;
    long long n, b;
    void init(long long n_) {
        n = n_;
        b = 0;
        long long d = (n + b) / 2;
        t1.set(n, d);
        t2.set(n, d - b - 1);
    }
    // Move trackers to state (n2, b2); consecutive states differ by one step.
    void moveTo(long long n2, long long b2) {
        long long d2 = (n2 + b2) / 2;
        t1.adjustTo(n2, d2);
        t2.adjustTo(n2, d2 - b2 - 1);
        n = n2;
        b = b2;
    }
    BigNat fHere() const { // f[n][b]
        BigNat x = t1.v;
        if (!t2.zero) x -= t2.v;
        return x;
    }
    // f[n-1][b+1]: completions if the next step is U. Requires b < n.
    BigNat fIfU() {
        moveTo(n - 1, b + 1);
        return fHere();
    }
};

static string unrankDyck(long long L, BigNat r) {
    DyckState st;
    st.init(L);
    string out;
    out.reserve(L);
    while (st.n > 0) {
        if (st.b == st.n) { // only D possible
            out.push_back('D');
            st.moveTo(st.n - 1, st.b - 1);
            continue;
        }
        BigNat fU = st.fIfU(); // trackers now at (n-1, b+1)
        if (r < fU) {
            out.push_back('U'); // stay at (n-1, b+1)
        } else {
            r -= fU;
            out.push_back('D');
            st.moveTo(st.n, st.b - 2); // (n-1, b+1) -> (n-1, b-1)
        }
    }
    return out;
}

static BigNat rankDyck(const string& B) {
    DyckState st;
    st.init((long long)B.size());
    BigNat rank;
    for (char c : B) {
        if (c == 'U') {
            st.moveTo(st.n - 1, st.b + 1);
        } else {
            if (st.b < st.n) {
                BigNat fU = st.fIfU(); // at (n-1, b+1)
                rank += fU;
                st.moveTo(st.n, st.b - 2);
            } else {
                st.moveTo(st.n - 1, st.b - 1);
            }
        }
    }
    return rank;
}

string alice(int N, string A) {
    BigNat r = rankBalanced(A);
    return unrankDyck(N + 20, r);
}

string bob(int N, string B) {
    BigNat r = rankDyck(B);
    return unrankBalanced(N, r);
}

#ifdef LOCAL_TEST
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    string A;
    cin >> A;
    string B = alice(N, A);
    cout << B << "\n";
    cout << bob(N, B) << "\n";
    return 0;
}
#endif
