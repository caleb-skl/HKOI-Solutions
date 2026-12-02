// M223G Gimmicks
// The number of trailing zeros of N! is the exponent of 5 in
// N! (there are always more factors of 2), given by Legendre's
// formula: sum over k of floor(N / 5^k). N <= 1e18, so the
// answer is below 2.5e17 and fits in 64 bits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    string out;
    out.reserve(T * 8);
    for (int i = 0; i < T; i++) {
        long long n;
        cin >> n;
        long long ans = 0;
        while (n > 0) {
            n /= 5;
            ans += n;
        }
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
