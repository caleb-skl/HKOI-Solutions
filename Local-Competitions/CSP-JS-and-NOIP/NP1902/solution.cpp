// NP1902 - Bus Transfer
// Deterministic simulation. A subway ride (type 0) always costs price_i
// and issues a voucher worth price_i. A bus ride (type 1) is free if a
// usable voucher exists, otherwise it costs price_i. A voucher is
// usable at most once, within 45 minutes of issue (t_bus - t_sub <= 45),
// and only when its value is at least the bus fare; among usable
// vouchers the earliest issued one is consumed.
//
// Vouchers are kept in per-price FIFO queues (price <= 1000). Issue
// order equals id order and times are nondecreasing, so the front of
// each queue is that price's earliest unused voucher; expired fronts
// (issue time more than 45 minutes before the current ride) are
// dropped lazily. A bus ride scans prices price..1000 and takes the
// smallest-id queue front.
#include <bits/stdc++.h>
using namespace std;

int main() {
    if (!freopen("transfer.in", "r", stdin)) return 0;
    if (!freopen("transfer.out", "w", stdout)) return 0;

    int n;
    if (!(cin >> n)) return 0;
    const int PMAX = 1000;
    vector<queue<int>> byPrice(PMAX + 1);
    vector<int> vTime;   // issue time per voucher id
    vector<int> vPrice;  // value per voucher id
    vTime.reserve(n);
    vPrice.reserve(n);
    long long total = 0;

    for (int k = 0; k < n; k++) {
        int type, price;
        long long t;
        cin >> type >> price >> t;
        if (type == 0) {
            total += price;
            int id = (int)vTime.size();
            vTime.push_back((int)t);
            vPrice.push_back(price);
            byPrice[price].push(id);
        } else {
            int bestId = -1, bestPrice = -1;
            for (int q = price; q <= PMAX; q++) {
                auto &qu = byPrice[q];
                while (!qu.empty() && t - vTime[qu.front()] > 45) qu.pop();
                if (!qu.empty() && (bestId < 0 || qu.front() < bestId)) {
                    bestId = qu.front();
                    bestPrice = q;
                }
            }
            if (bestId >= 0) {
                byPrice[bestPrice].pop(); // consume the voucher
            } else {
                total += price;
            }
        }
    }
    cout << total << "\n";
    return 0;
}
