#include <bits/stdc++.h>
using namespace std;

// NP1504: for a fixed farthest household j, the best choice
// of X households is j itself plus the X-1 largest A values
// among the first j-1 households, giving
// 2*S_j + A_j + topSum_{j-1}(X-1). A household j can be
// ignored as the farthest whenever a later household j' has
// A_{j'} >= A_j: j' offers a superset of choosable
// households, S_{j'} >= S_j and at least as much pitching
// value, so it dominates j for every X. The surviving
// candidates are the suffix maxima of A — and since
// A_i < 1000 there are at most 1000 of them. For each
// candidate, the top-sum array of its prefix is rebuilt
// from the running frequency table of A values in O(N);
// total O(1000 * N).

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("salesman.in", "r", stdin)) return 0;
    if (!freopen("salesman.out", "w", stdout)) return 0;
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> S(N + 1), A(N + 1);
    for (int i = 1; i <= N; i++) cin >> S[i];
    for (int i = 1; i <= N; i++) cin >> A[i];
    // candidate farthest households: suffix maxima of A
    vector<int> cand;
    long long sufMax = -1;
    for (int j = N; j >= 1; j--) {
        if (A[j] > sufMax) {
            cand.push_back(j);
            sufMax = A[j];
        }
    }
    reverse(cand.begin(), cand.end());
    vector<long long> ans(N + 1, 0);
    vector<int> freq(1000, 0);
    vector<long long> topSum(N + 1, 0);
    size_t ci = 0;
    for (int j = 1; j <= N; j++) {
        if (ci < cand.size() && cand[ci] == j) {
            // topSum[t] = sum of t largest A among first j-1
            int t = 0;
            topSum[0] = 0;
            for (int v = 999; v >= 0 && t < j - 1; v--) {
                for (int c = 0; c < freq[v] && t < j - 1; c++) {
                    topSum[t + 1] = topSum[t] + v;
                    t++;
                }
            }
            for (int X = 1; X <= j; X++) {
                long long val = 2 * S[j] + A[j] + topSum[X - 1];
                if (val > ans[X]) ans[X] = val;
            }
            ci++;
        }
        freq[(size_t)A[j]]++;
    }
    string out;
    for (int X = 1; X <= N; X++) {
        out.append(to_string(ans[X]));
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
