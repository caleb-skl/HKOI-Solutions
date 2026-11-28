#include <iostream>
using namespace std;
int main() {
    int n, q;
    cin >> n >> q;
    int values[100];
    for (int i = 0; i < n; ++i) {
        cin >> values[i];
    }
    long long prefix[101];
    prefix[0] = 0;
    for (int i = 1; i <= n; ++i) {
        prefix[i] = prefix[i - 1] + values[i - 1];
    }
    for (int i = 0; i < q; ++i) {
        int l, r;
        cin >> l >> r;
        cout << prefix[r] - prefix[l - 1] << "\n";
    }
    return 0;
}
