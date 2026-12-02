// M2205 Subsample
// Subsequence queries on an array with point updates.
// Greedy matching is optimal: repeatedly take the earliest
// occurrence of the next needed value after the current
// position.  One ordered set of positions per distinct
// value gives each "next occurrence" in O(log N); updates
// move one position between two sets.  Total pattern length
// is at most 1e6.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long R;
    if (!(cin >> N >> R)) return 0;
    vector<int> A(N + 1);
    unordered_map<int, set<int>> pos;
    pos.reserve(N * 2);
    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        pos[A[i]].insert(i);
    }
    int Q;
    cin >> Q;
    string out;
    for (int i = 0; i < Q; i++) {
        int t;
        cin >> t;
        if (t == 1) {
            int P, X;
            cin >> P >> X;
            if (A[P] != X) {
                pos[A[P]].erase(P);
                pos[X].insert(P);
                A[P] = X;
            }
        } else {
            int Mi;
            cin >> Mi;
            int cur = 0;
            bool ok = true;
            for (int j = 0; j < Mi; j++) {
                int b;
                cin >> b;
                if (!ok) continue;
                auto it = pos.find(b);
                if (it == pos.end()) { ok = false; continue; }
                auto itr = it->second.upper_bound(cur);
                if (itr == it->second.end()) ok = false;
                else cur = *itr;
            }
            out += ok ? "Yes\n" : "No\n";
        }
    }
    cout << out;
    return 0;
}
