// M1222 Longest Increasing Subsequence
// Length of the longest strictly increasing subsequence.
// Patience method: tails[l] = smallest possible last element of an
// increasing subsequence of length l + 1; for strictly increasing
// subsequences each x replaces the first tail >= x (lower_bound).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> tails;
    tails.reserve(N);
    for (int i = 0; i < N; i++) {
        long long x;
        cin >> x;
        auto it = lower_bound(tails.begin(), tails.end(), (int)x);
        if (it == tails.end()) tails.push_back((int)x);
        else *it = (int)x;
    }
    cout << tails.size() << "\n";
    return 0;
}
