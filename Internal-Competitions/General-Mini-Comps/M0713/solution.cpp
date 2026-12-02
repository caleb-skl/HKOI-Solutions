// M0713 Cream Soda
// The middle coin when sorted by reflectiveness: the median.
// nth_element finds it in O(N) for N up to 5,000,000.  The
// story guarantees an odd number of coins; for an even count
// (not excluded by the printed input bound) this prints the
// lower of the two middle values.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    nth_element(a.begin(), a.begin() + (N - 1) / 2, a.end());
    cout << a[(N - 1) / 2] << "\n";
    return 0;
}
