// M0532 Program Loader
// Offline paging: memory holds K programs; a request for a
// loaded program is free, otherwise it is loaded (evicting
// when full).  Belady's rule -- evict the loaded program
// whose next use is furthest in the future (or never) -- is
// optimal.  Next-use positions are precomputed in one reverse
// pass; K <= 100 so a linear scan for the victim is fine.
// N <= 50000.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int K, N, M;
    if (!(cin >> K >> N >> M)) return 0;
    vector<int> p(N);
    for (int i = 0; i < N; i++) cin >> p[i];
    const int INF = N + 5;
    vector<int> nxt(N + 1, INF);
    vector<int> last(M + 1, INF);
    for (int i = N - 1; i >= 0; i--) {
        nxt[i] = last[p[i]];
        last[p[i]] = i;
    }
    vector<int> nextUse(M + 1, INF);
    vector<char> inMem(M + 1, 0);
    int loaded = 0;
    long long loads = 0;
    for (int i = 0; i < N; i++) {
        int prog = p[i];
        nextUse[prog] = nxt[i];
        if (inMem[prog]) continue;
        loads++;
        if (loaded == K) {
            int victim = -1, far = -1;
            for (int q = 1; q <= M; q++) {
                if (inMem[q] && nextUse[q] > far) {
                    far = nextUse[q];
                    victim = q;
                }
            }
            inMem[victim] = 0;
            loaded--;
        }
        inMem[prog] = 1;
        loaded++;
    }
    cout << loads << "\n";
    return 0;
}
