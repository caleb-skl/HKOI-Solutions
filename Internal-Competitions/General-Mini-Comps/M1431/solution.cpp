// M1431 Comparing Game (interactive)
// Find the positions of the maximum and minimum cards among n
// positions using at most floor(1.5n) comparison queries
// "Q a b" -> 1 if card a is larger than card b, else 0.
// Pair up positions and compare inside each pair (floor(n/2)
// queries): the winners are the only maximum candidates and the
// losers the only minimum candidates (an unpaired position is a
// candidate for both). Then scan each candidate set:
// total = floor(n/2) + (ceil(n/2)-1) + (ceil(n/2)-1) <= floor(1.5n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    auto ask = [&](int a, int b) -> bool {
        cout << "Q " << a << ' ' << b << "\n" << flush;
        int k;
        cin >> k;
        return k == 1;
    };
    if (n == 1) {
        cout << "A 1 1\n" << flush;
        return 0;
    }
    vector<int> winCand, loseCand;
    for (int i = 1; i + 1 <= n; i += 2) {
        if (ask(i, i + 1)) {
            winCand.push_back(i);
            loseCand.push_back(i + 1);
        } else {
            winCand.push_back(i + 1);
            loseCand.push_back(i);
        }
    }
    if (n % 2 == 1) {
        winCand.push_back(n);
        loseCand.push_back(n);
    }
    int mx = winCand[0];
    for (size_t i = 1; i < winCand.size(); i++) {
        if (ask(winCand[i], mx)) mx = winCand[i];
    }
    int mn = loseCand[0];
    for (size_t i = 1; i < loseCand.size(); i++) {
        if (ask(mn, loseCand[i])) mn = loseCand[i];
    }
    cout << "A " << mx << ' ' << mn << "\n" << flush;
    return 0;
}
