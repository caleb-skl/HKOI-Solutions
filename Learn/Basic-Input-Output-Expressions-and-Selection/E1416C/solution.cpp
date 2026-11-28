#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    if (!(cin >> N)) return 0;
    if (N > 0) cout << "Positive\n";
    else if (N == 0) cout << "Zero\n";
    else cout << "Negative\n";
    return 0;
}
