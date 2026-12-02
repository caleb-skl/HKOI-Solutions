// M1821 Contest Score
// S is achievable iff S = a*P + b*F for some a, b >= 0 with a + b <= K.
// K <= 100, so iterate a directly for each query.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K, P, F;
    if (!(cin >> N >> K >> P >> F)) return 0;
    string out;
    out.reserve(N);
    for (int i = 0; i < N; i++) {
        long long S;
        cin >> S;
        bool ok = false;
        for (long long a = 0; a <= K && a * P <= S; a++) {
            long long rem = S - a * P;
            if (rem % F == 0 && rem / F <= K - a) { ok = true; break; }
        }
        out.push_back(ok ? '1' : '0');
    }
    cout << out << "\n";
    return 0;
}
