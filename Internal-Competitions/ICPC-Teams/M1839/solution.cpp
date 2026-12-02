// M1839 No sort, no search
// Maintain the filled cells in an ordered map. The non-blank
// subsequence of a range fails to be non-decreasing iff some
// pair of globally consecutive filled cells inside the range
// descends; keep the set of descent positions (left cell of
// each descending consecutive pair) — a range query needs only
// the first descent at or after L, checking its successor also
// lies in the range. Presence of a value is answered with a
// value -> ordered positions map. All operations O(log n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    map<int,int> cell;                    // position -> value (filled only)
    map<int, set<int>> byVal;             // value -> positions
    set<int> descents;                    // positions p where value[p] > value[next filled]
    auto refresh = [&](map<int,int>::iterator it) {
        int p = it->first;
        auto nx = next(it);
        if (nx != cell.end() && it->second > nx->second) descents.insert(p);
        else descents.erase(p);
    };
    for (int i = 0; i < N; i++) {
        string op;
        cin >> op;
        if (op == "write") {
            int X, Y;
            cin >> X >> Y;
            auto it = cell.find(Y);
            if (it != cell.end()) {
                byVal[it->second].erase(Y);
                // removing Y: predecessor's descent status changes below via refresh
            }
            auto res = cell.insert_or_assign(Y, X);
            it = res.first;
            byVal[X].insert(Y);
            if (it != cell.begin()) refresh(prev(it));
            refresh(it);
        } else {  // ask
            int X, L, R;
            cin >> X >> L >> R;
            bool unsorted = false;
            auto dit = descents.lower_bound(L);
            if (dit != descents.end() && *dit < R) {
                auto cit = cell.find(*dit);
                auto nx = next(cit);
                if (nx != cell.end() && nx->first <= R) unsorted = true;
            }
            if (unsorted) {
                cout << "No sort, no search\n";
            } else {
                bool present = false;
                auto vit = byVal.find(X);
                if (vit != byVal.end()) {
                    auto pit = vit->second.lower_bound(L);
                    if (pit != vit->second.end() && *pit <= R) present = true;
                }
                cout << (present ? "Yes\n" : "No\n");
            }
        }
    }
    return 0;
}
