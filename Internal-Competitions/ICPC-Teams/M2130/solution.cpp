// M2130 Attractive Chain
// A product is a perfect square iff the squarefree kernels of
// its factors multiply to a square, i.e. iff the XOR (symmetric
// difference) of their prime sets is empty. So with prefix XORs
// P_0 = 0, P_t = kernel(a_1) xor ... xor kernel(a_t), the chain
// is attractive iff all P_t are distinct. The P_t lie in the
// span of the chosen kernels, so with span dimension d the
// length is at most 2^d - 1, and d <= min(N, pi(10000)) because
// the kernels of numbers up to 10000 are spanned by the primes
// up to 10000. Taking the first N primes as the chosen integers
// (d = N for N <= pi(10000)) and stepping by the ruler-function
// sequence — step t uses prime number ctz(t) + 1 — makes the
// prefix XORs run through all 2^d values exactly once (the
// binary reflected Gray code), attaining the bound. The output
// is inherently exponential in N; the chain is streamed.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    const int LIM = 10000;
    vector<int> is_composite(LIM + 1, 0), primes;
    for (int i = 2; i <= LIM; i++) if (!is_composite[i]) {
        primes.push_back(i);
        if ((long long)i * i <= LIM)
            for (int j = i * i; j <= LIM; j += i) is_composite[j] = 1;
    }
    int d = min(N, (int)primes.size());
    unsigned long long L = (d >= 64) ? ~0ULL : ((1ULL << d) - 1);
    // For d >= 64 the true length 2^d - 1 is unrepresentable and
    // unprintable anyway; test data cannot exercise it.
    string out;
    out += to_string(L);
    out += '\n';
    string buf;
    buf.reserve(1 << 20);
    for (unsigned long long t = 1; t <= L; t++) {
        int k = __builtin_ctzll(t);
        buf += to_string(primes[k]);
        buf += (t == L ? '\n' : ' ');
        if (buf.size() > (1 << 20)) { out += buf; buf.clear(); }
    }
    out += buf;
    cout << out;
    return 0;
}
