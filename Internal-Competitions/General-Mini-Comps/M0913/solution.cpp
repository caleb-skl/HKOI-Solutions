// M0913 ls
// Maintain a directory of files (names are integers) under:
//   1 x  create file x
//   2 x  delete file x
//   3    list by access time
//   4    list by file name (numerically)
// "Access time" is the creation time -- the sample's listings
// are in creation order, oldest first -- so each file carries
// the counter of its creation operation.  Two ordered sets keep
// the files sorted by (creation time) and by name; listings are
// printed in that order, names separated by single spaces.
// Creating an existing file refreshes its access time; deleting
// a missing file does nothing (the statement does not address
// either case).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    set<pair<long long, int>> byTime; // (creation counter, name)
    set<int> byName;
    unordered_map<int, long long> when;
    long long tick = 0;
    string out;
    for (int i = 0; i < N; i++) {
        int op;
        cin >> op;
        if (op == 1) {
            int x; cin >> x;
            auto it = when.find(x);
            if (it != when.end()) byTime.erase({it->second, x});
            when[x] = ++tick;
            byTime.insert({tick, x});
            byName.insert(x);
        } else if (op == 2) {
            int x; cin >> x;
            auto it = when.find(x);
            if (it != when.end()) {
                byTime.erase({it->second, x});
                when.erase(it);
                byName.erase(x);
            }
        } else if (op == 3) {
            bool first = true;
            for (auto& e : byTime) {
                if (!first) out += ' ';
                first = false;
                out += to_string(e.second);
            }
            out += '\n';
        } else if (op == 4) {
            bool first = true;
            for (int x : byName) {
                if (!first) out += ' ';
                first = false;
                out += to_string(x);
            }
            out += '\n';
        }
    }
    cout << out;
    return 0;
}
