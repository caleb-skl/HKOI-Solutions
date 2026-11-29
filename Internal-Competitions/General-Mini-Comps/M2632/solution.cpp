#include <bits/stdc++.h>
using namespace std;

// Provided by the grader (declared in sightseeing.h).
void construct_itinerary(vector<int> P);

// Greedy: repeatedly visit any attraction that is the last unvisited member
// of some friend's set. An attraction that completes a set stays available
// until visited, and if the greedy gets stuck then the set of visited
// attractions X has the property that the first attraction outside X in any
// valid itinerary would have been available -- contradiction. So any order
// of choosing available attractions decides the instance correctly.
bool sightseeing(int N, int K, vector<vector<int>> S) {
    vector<vector<int>> inSets(N + 1);
    vector<int> cnt(K);
    vector<long long> remSum(K);
    for (int j = 0; j < K; j++) {
        cnt[j] = (int)S[j].size();
        long long s = 0;
        for (int x : S[j]) {
            inSets[x].push_back(j);
            s += x;
        }
        remSum[j] = s;
    }
    vector<char> inq(N + 1, 0), picked(N + 1, 0);
    queue<int> q;
    auto avail = [&](int x) {
        if (!picked[x] && !inq[x]) {
            q.push(x);
            inq[x] = 1;
        }
    };
    for (int j = 0; j < K; j++)
        if (cnt[j] == 1) avail((int)remSum[j]);
    vector<int> P;
    P.reserve(N);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        if (picked[x]) continue;
        picked[x] = 1;
        P.push_back(x);
        for (int j : inSets[x]) {
            remSum[j] -= x;
            if (--cnt[j] == 1) avail((int)remSum[j]);
        }
    }
    if ((int)P.size() != N) return false;
    construct_itinerary(P);
    return true;
}

#ifdef LOCAL_TEST
static vector<int> gP;
void construct_itinerary(vector<int> P) { gP = P; }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<vector<int>> S(K);
    for (int j = 0; j < K; j++) {
        int sz;
        cin >> sz;
        S[j].resize(sz);
        for (int i = 0; i < sz; i++) cin >> S[j][i];
    }
    if (!sightseeing(N, K, move(S))) {
        cout << "No\n";
        return 0;
    }
    cout << "Yes\n";
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << gP[i];
    }
    cout << "\n";
    return 0;
}
#endif
