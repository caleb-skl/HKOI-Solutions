#include <bits/stdc++.h>
using namespace std;

// NP2014 greedy snake. The game always follows the
// "always-eat" chain (the strongest eats the weakest each
// round) up to the first refusal: a snake eats iff it is not
// eaten during the optimal continuation, and prefers eating
// when it survives. The chain is simulated with two lazy
// heaps; then a backward pass over the chain finds the
// refusals: scanning eats from last to first, keep the set of
// victims of the eats that will happen before the next
// refusal; an eater in that set refuses (and the set resets).
// The first refusal ends the game. (Validated against a
// recursive game solver on random small instances.)

struct MaxCmp {
    bool operator()(const array<long long, 3> &x, const array<long long, 3> &y) const {
        if (x[0] != y[0]) return x[0] < y[0];  // value
        return x[1] < y[1];                    // id
    }
};
struct MinCmp {
    bool operator()(const array<long long, 3> &x, const array<long long, 3> &y) const {
        if (x[0] != y[0]) return x[0] > y[0];
        return x[1] > y[1];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!freopen("snakes.in", "r", stdin)) return 0;
    if (!freopen("snakes.out", "w", stdout)) return 0;
    int T;
    if (!(cin >> T)) return 0;
    vector<long long> a;
    int n = 0;
    vector<int> eaters, victims;
    vector<long long> ver;
    vector<char> dead;
    for (int tc = 0; tc < T; tc++) {
        if (tc == 0) {
            cin >> n;
            a.assign(n, 0);
            for (int i = 0; i < n; i++) cin >> a[i];
        } else {
            int k;
            cin >> k;
            for (int i = 0; i < k; i++) {
                int x;
                long long y;
                cin >> x >> y;
                a[x - 1] = y;
            }
        }
        if (n <= 1) {
            cout << n << "\n";
            continue;
        }
        // simulate the always-eat chain
        eaters.clear(); victims.clear();
        eaters.reserve(n - 1); victims.reserve(n - 1);
        ver.assign(n, 0);
        dead.assign(n, 0);
        priority_queue<array<long long, 3>, vector<array<long long, 3>>, MaxCmp> mx;
        priority_queue<array<long long, 3>, vector<array<long long, 3>>, MinCmp> mn;
        for (int i = 0; i < n; i++) {
            mx.push({a[i], i, 0});
            mn.push({a[i], i, 0});
        }
        vector<long long> cur = a;
        int alive = n;
        auto cleanMx = [&]() {
            while (true) {
                auto &tp = mx.top();
                int id = (int)tp[1];
                if (!dead[id] && tp[2] == ver[id]) break;
                mx.pop();
            }
        };
        auto cleanMn = [&]() {
            while (true) {
                auto &tp = mn.top();
                int id = (int)tp[1];
                if (!dead[id] && tp[2] == ver[id]) break;
                mn.pop();
            }
        };
        while (alive > 1) {
            cleanMx();
            int eater = (int)mx.top()[1];
            cleanMn();
            int victim = (int)mn.top()[1];
            eaters.push_back(eater);
            victims.push_back(victim);
            cur[eater] -= cur[victim];
            dead[victim] = 1;
            ver[eater]++;
            mx.push({cur[eater], eater, ver[eater]});
            mn.push({cur[eater], eater, ver[eater]});
            alive--;
        }
        // backward pass for the first refusal
        vector<char> inVA(n, 0);
        vector<int> vaList;
        int firstCut = -1;  // 0-based eat index that is refused
        for (int j = n - 2; j >= 0; j--) {
            if (inVA[eaters[j]]) {
                if (firstCut < 0 || j < firstCut) firstCut = j;
                for (int v : vaList) inVA[v] = 0;
                vaList.clear();
            } else {
                if (!inVA[victims[j]]) {
                    inVA[victims[j]] = 1;
                    vaList.push_back(victims[j]);
                }
            }
        }
        int survivors = (firstCut < 0) ? 1 : (n - firstCut);
        cout << survivors << "\n";
    }
    return 0;
}
