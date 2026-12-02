// M2214 Fluctuating Market
//
// Q events: buy an item of value v (type 1); sell the greatest-value
// owned item and report its current value, or -1 if none (type 2);
// add x to every owned item's value, removing items that drop below 0
// (type 3). At the end, report the total value of the owned items.
//
// Keep a global additive offset G (the sum of all type-3 adjustments).
// An item bought with value v when the offset is G0 stores the base
// b = v - G0; its current value is always b + G, so type-3 events
// never touch the stored items. Two lazy heaps over the bases, keyed
// also by a unique item id:
//   * a max-heap, whose top (among live items) is the item to sell;
//   * a min-heap, whose top (among live items) breaks first: after
//     each type-3 event, purge live items with b + G < 0. An item at
//     exactly 0 survives. Each item is purged at most once overall.
// Entries of items already sold or broken are skipped lazily via an
// alive flag. Maintaining the live count and the sum of live bases
// gives the final total as sumBase + count * G. Every operation is
// O(log Q) amortised. Bases and single values fit in int64
// (|G| <= Q * 10^9 = 2 * 10^14); the running sum of bases is kept in
// __int128 so no intermediate total can overflow.
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    if (!(cin >> Q)) return 0;

    priority_queue<pair<ll, int>> mx;  // (base, id), greatest on top
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> mn;
    vector<char> alive;
    alive.reserve(Q + 1);
    alive.push_back(0);  // ids start at 1

    ll G = 0;            // global offset
    ll liveCount = 0;
    __int128 sumBase = 0;
    int nextId = 0;

    string out;
    for (int e = 0; e < Q; e++) {
        int type;
        cin >> type;
        if (type == 1) {
            ll v;
            cin >> v;
            ll base = v - G;
            int id = ++nextId;
            alive.push_back(1);
            mx.push({base, id});
            mn.push({base, id});
            liveCount++;
            sumBase += base;
        } else if (type == 2) {
            while (!mx.empty() && !alive[mx.top().second]) mx.pop();
            if (mx.empty()) {
                out += "-1\n";
            } else {
                auto [base, id] = mx.top();
                mx.pop();
                alive[id] = 0;
                liveCount--;
                sumBase -= base;
                out += to_string(base + G);
                out += '\n';
            }
        } else {  // type == 3
            ll x;
            cin >> x;
            G += x;
            while (!mn.empty()) {
                auto [base, id] = mn.top();
                if (!alive[id]) { mn.pop(); continue; }
                if (base + G >= 0) break;
                mn.pop();
                alive[id] = 0;
                liveCount--;
                sumBase -= base;
            }
        }
    }

    __int128 total = sumBase + (__int128)liveCount * G;
    // Print the (non-negative) total; total fits in int64 on valid
    // tests, but print the __int128 exactly regardless.
    if (total == 0) {
        out += "0\n";
    } else {
        string digits;
        __int128 t = total;
        bool neg = false;
        if (t < 0) { neg = true; t = -t; }
        while (t > 0) {
            digits.push_back(char('0' + int(t % 10)));
            t /= 10;
        }
        if (neg) out += '-';
        reverse(digits.begin(), digits.end());
        out += digits;
        out += '\n';
    }
    cout << out;
    return 0;
}
