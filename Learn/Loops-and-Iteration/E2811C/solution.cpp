#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long a, b;
    int K;
    if (!(cin >> a >> b)) return 0;
    if (!(cin >> K)) return 0;
    for (int i = 0; i < K; i++) {
        long long na = b;
        long long nb = a + b;
        a = na;
        b = nb;
    }
    cout << a << ' ' << b << '\n';
    return 0;
}
