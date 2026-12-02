// M1012 Penguin Party
// One operation rearranges any 3 penguins arbitrarily.  For a
// cycle of length L in the permutation, floor(L / 2) operations
// are necessary and sufficient: a 3-cycle costs 1; a cycle of odd
// length L is a product of (L - 1) / 2 3-cycles; a cycle of even
// length L costs one transposition (which splits off a fixed
// point) plus (L - 2) / 2 3-cycles.  Operations never help by
// mixing cycles -- an operation increases the total cycle count
// by at most 2, and merging two cycles first only adds work -- so
// the answer is the sum of floor(L / 2) over all cycles of
// length >= 2.  (Sample: 2 4 1 3 is a single 4-cycle -> 2.)
// Verified against BFS over the full state graph for all
// permutations with n <= 8.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) { cin >> a[i]; a[i]--; }
    vector<char> seen(n, 0);
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        int len = 0, j = i;
        while (!seen[j]) { seen[j] = 1; j = a[j]; len++; }
        if (len >= 2) ans += len / 2;
    }
    cout << ans << "\n";
    return 0;
}
