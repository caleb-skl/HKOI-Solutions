// M1811 Almost Constant
// Count subarrays whose value -- max element minus min element -- is at
// most K.  (The statement's formula was transcribed as a max adjacent
// difference, but Sample 2 refutes that: its adjacent differences are
// all <= K, which would give 66, while the expected output 29 is exactly
// the range-based count.  Samples 1 and 3 agree with both readings.)
// Two pointers with monotonic deques for the sliding min/max, O(N).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    deque<int> mn, mx;
    long long ans = 0;
    int left = 0;
    for (int r = 0; r < N; r++) {
        while (!mn.empty() && a[mn.back()] >= a[r]) mn.pop_back();
        mn.push_back(r);
        while (!mx.empty() && a[mx.back()] <= a[r]) mx.pop_back();
        mx.push_back(r);
        while (a[mx.front()] - a[mn.front()] > K) {
            if (mn.front() == left) mn.pop_front();
            if (mx.front() == left) mx.pop_front();
            left++;
        }
        ans += (r - left + 1);
    }
    cout << ans << "\n";
    return 0;
}
