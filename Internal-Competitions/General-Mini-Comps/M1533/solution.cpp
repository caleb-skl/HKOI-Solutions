// M1533 Bridge Routing
// If x cars use bridge i, each takes t_i + (x-1) c_i, so the bridge
// contributes x*t_i + x(x-1)*c_i in total. The marginal cost of the
// (x+1)-th car on bridge i is t_i + 2x*c_i, which is increasing in x;
// hence assigning cars one by one to the currently cheapest marginal
// bridge (min-heap) is optimal.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> t(M), c(M);
    for (int i = 0; i < M; i++) cin >> t[i];
    for (int i = 0; i < M; i++) cin >> c[i];
    // heap entries: (next marginal cost, bridge, cars already assigned)
    using Node = tuple<long long, int, long long>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    for (int i = 0; i < M; i++) pq.push({t[i], i, 0});
    long long ans = 0;
    for (long long k = 0; k < N; k++) {
        auto [cost, i, x] = pq.top(); pq.pop();
        ans += cost;
        pq.push({t[i] + 2 * (x + 1) * c[i], i, x + 1});
    }
    cout << ans << "\n";
    return 0;
}
