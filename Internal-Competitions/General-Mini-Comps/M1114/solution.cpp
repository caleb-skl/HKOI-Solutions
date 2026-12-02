// M1114 Sorting Stack
// One operation pulls any book out and puts it on top.  Books that
// are never pulled keep their relative order and end up below all
// pulled books, so in the final stack 1, 2, ..., N (top to bottom)
// the unpulled books must be exactly some suffix j+1, ..., N,
// appearing in that order as a subsequence of the initial stack,
// while the pulled books 1..j can always be pulled in the order
// j, j-1, ..., 1 to land on top in order.  Minimising operations
// means maximising the suffix: find the longest chain of
// consecutive values ending at N whose positions in the initial
// stack are increasing; the answer is N minus its length.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> pos(N + 1);
    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        pos[x] = i;
    }
    int len = 1;
    for (int v = N - 1; v >= 1; v--) {
        if (pos[v] < pos[v + 1]) len++;
        else break;
    }
    cout << (N - len) << "\n";
    return 0;
}
