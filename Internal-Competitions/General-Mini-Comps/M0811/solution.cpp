// M0811 Alice's Bookshelf
// Commands: 1 X puts a book numbered X on the shelf; 2 prints
// the smallest number present; 3 prints the largest; 4 removes
// the smallest book; 5 removes the largest book.  Books are a
// multiset (adding the same number twice puts two books;
// removals take one copy -- the statement does not address
// duplicates, this is the natural reading).  A Fenwick tree over
// the frequency array (X <= 100,000) finds the smallest/largest
// present value by order statistics.  Commands on an empty shelf
// are undefined in the statement and are ignored here.
#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> b;
    BIT(int n = 0) : n(n), b(n + 1, 0) {}
    void add(int i, int d) { for (; i <= n; i += i & -i) b[i] += d; }
    int sumPrefix(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += b[i]; return s; }
    // smallest index with prefix sum >= k (k >= 1, total >= k)
    int kth(int k) const {
        int i = 0, pw = 1;
        while ((pw << 1) <= n) pw <<= 1;
        for (int step = pw; step; step >>= 1) {
            int ni = i + step;
            if (ni <= n && b[ni] < k) { k -= b[ni]; i = ni; }
        }
        return i + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    BIT bit(100000);
    long long total = 0;
    string out;
    for (int i = 0; i < N; i++) {
        int op;
        cin >> op;
        if (op == 1) {
            int X; cin >> X;
            bit.add(X, 1);
            total++;
        } else if (op == 2) {
            if (total > 0) { out += to_string(bit.kth(1)); out += '\n'; }
        } else if (op == 3) {
            if (total > 0) { out += to_string(bit.kth((int)total)); out += '\n'; }
        } else if (op == 4) {
            if (total > 0) { bit.add(bit.kth(1), -1); total--; }
        } else if (op == 5) {
            if (total > 0) { bit.add(bit.kth((int)total), -1); total--; }
        }
    }
    cout << out;
    return 0;
}
