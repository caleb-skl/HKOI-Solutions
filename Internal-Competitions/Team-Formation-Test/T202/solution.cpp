#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!getline(cin, S)) return 0;
    getline(cin, T);
    long long n = (long long)S.size();
    long long mT = (long long)T.size();
    vector<long long> quota(26, 0);
    for (char ch : S) quota[ch - 'a']++;
    // scan T right-to-left; keep position when its char still has quota
    vector<long long> dcross; // dcross[t] = cross_{t+1} - cross_t = (mT - p_{t+1}) - t
    long long run = 0; // sum of (mT - p_i) over kept so far
    vector<long long> crossArr(1, 0); // crossArr[t]
    long long t = 0;
    for (long long j = mT - 1; j >= 0; j--) {
        int c = T[j] - 'a';
        if (quota[c] > 0) {
            quota[c]--;
            long long p = j + 1; // 1-based position
            dcross.push_back((mT - p) - t);
            run += (mT - p);
            t++;
            crossArr.push_back(run - t * (t - 1) / 2);
        }
    }
    long long tmax = t;
    int Q;
    cin >> Q;
    for (int i = 0; i < Q; i++) {
        long long C, D;
        cin >> C >> D;
        // cost(t) = D*(n - t) + C*crossArr[t]; convex: dcost(t->t+1) = -D + C*dcross[t]
        // find first t in [0, tmax-1] with C*dcross[t] >= D -> optimum near there
        long long lo = 0, hi = tmax;
        if (C == 0) {
            lo = tmax; // inserts free: keep everything (cost falls with t if D>0; any t if D==0)
            if (D == 0) lo = 0;
        } else {
            long long a = 0, b = tmax; // invariant: answer boundary in [a, b]
            while (a < b) {
                long long mid = (a + b) / 2;
                __int128 lhs = (__int128)C * (mid < tmax ? dcross[mid] : (long long)4e18);
                if (mid >= tmax || lhs >= D) b = mid; else a = mid + 1;
            }
            lo = a;
        }
        __int128 best = -1;
        for (long long cand = max(0LL, lo - 2); cand <= min(tmax, lo + 2); cand++) {
            __int128 cost = (__int128)D * (n - cand) + (__int128)C * crossArr[cand];
            if (best < 0 || cost < best) best = cost;
        }
        long long ans = (long long)best;
        cout << ans << "\n";
    }
    return 0;
}
