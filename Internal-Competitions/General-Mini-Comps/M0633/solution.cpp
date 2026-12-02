// M0633 Children's Game
// Arrange the numbers so their concatenation is the largest
// possible integer: sort by the comparator a before b iff
// a+b > b+a (string concatenation), the classic exchange
// argument.  Numbers have up to 20 digits, so they are kept
// as strings throughout.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    sort(a.begin(), a.end(), [](const string& x, const string& y) {
        return x + y > y + x;
    });
    for (auto& s : a) cout << s;
    cout << "\n";
    return 0;
}
