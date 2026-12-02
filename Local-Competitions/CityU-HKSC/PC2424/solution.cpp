#include <bits/stdc++.h>
using namespace std;

// PC2424: square-root decomposition. Hero state: hp
// (base, without the block lazy add) and shields; dead
// (hp < 0 once effective) is forever. Per block: lazy HP
// add (alive heroes only), lazy shield decrement, the
// alive heroes' base HPs kept sorted ascending with a
// head pointer so deaths after a full-block damage are
// popped from the low end (each hero dies once), alive
// min/max shield, dead count.
// Attack on a full block: if the minimum alive shield is
// >= 1, every alive shield drops by one (lazy). Else if
// the maximum alive shield is 0, apply the damage as a
// lazy HP add and pop the heroes that fall below 0.
// Otherwise the block is pushed and processed hero by
// hero — such a pass consumes at least one shield in the
// block, and total shields are bounded by the number of
// type-3 events, so the total hero-by-hero work over
// full blocks is O(block size x total shields). Partial
// blocks are pushed and processed directly, then rebuilt.
// Heals skip dead heroes (they are absent from the alive
// structures); shields only block attacks.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> hp(N + 1);
    for (int i = 1; i <= N; i++) cin >> hp[i];
    vector<long long> shield(N + 1, 0);
    vector<char> dead(N + 1, 0);
    for (int i = 1; i <= N; i++) if (hp[i] < 0) dead[i] = 1;

    const int B = 350;
    int nb = (N + B - 1) / B;
    struct Block {
        long long lazyAdd = 0;
        long long lazyShield = 0;      // subtract from alive shields
        vector<int> sortedAlive;       // hero ids by base hp ascending
        int head = 0;                  // first not-yet-dead in sortedAlive
        long long minShield = 0, maxShield = 0;  // effective, alive only
        int deadCnt = 0;
        int aliveCnt = 0;
    };
    vector<Block> blk(nb);
    auto blockOf = [&](int i) { return (i - 1) / B; };
    auto blockL = [&](int b) { return b * B + 1; };
    auto blockR = [&](int b) { return min(N, (b + 1) * B); };

    function<void(int)> rebuild = [&](int b) {
        Block& bl = blk[b];
        bl.sortedAlive.clear();
        bl.head = 0;
        bl.deadCnt = 0;
        bl.aliveCnt = 0;
        long long mn = LLONG_MAX, mx = LLONG_MIN;
        for (int i = blockL(b); i <= blockR(b); i++) {
            if (dead[i]) { bl.deadCnt++; continue; }
            bl.aliveCnt++;
            bl.sortedAlive.push_back(i);
            long long s = shield[i] - bl.lazyShield;
            mn = min(mn, s); mx = max(mx, s);
        }
        sort(bl.sortedAlive.begin(), bl.sortedAlive.end(),
             [&](int a, int c) { return hp[a] < hp[c]; });
        bl.minShield = bl.aliveCnt ? mn : 0;
        bl.maxShield = bl.aliveCnt ? mx : 0;
    };
    function<void(int)> applyDeaths = [&](int b) {
        Block& bl = blk[b];
        while (bl.head < (int)bl.sortedAlive.size()) {
            int i = bl.sortedAlive[bl.head];
            if (hp[i] + bl.lazyAdd < 0) {
                dead[i] = 1;
                bl.head++;
                bl.deadCnt++;
                bl.aliveCnt--;
            } else break;
        }
        // recompute shield min/max over the remaining alive
        if (bl.aliveCnt == 0) { bl.minShield = bl.maxShield = 0; return; }
        long long mn = LLONG_MAX, mx = LLONG_MIN;
        for (int k = bl.head; k < (int)bl.sortedAlive.size(); k++) {
            int i = bl.sortedAlive[k];
            long long s = shield[i] - bl.lazyShield;
            mn = min(mn, s); mx = max(mx, s);
        }
        bl.minShield = mn; bl.maxShield = mx;
    };
    function<void(int)> push = [&](int b) {
        Block& bl = blk[b];
        if (bl.lazyAdd != 0 || bl.lazyShield != 0) {
            for (int i = blockL(b); i <= blockR(b); i++) {
                if (dead[i]) continue;
                hp[i] += bl.lazyAdd;
                shield[i] -= bl.lazyShield;
            }
            bl.lazyAdd = 0;
            bl.lazyShield = 0;
        }
    };
    for (int b = 0; b < nb; b++) rebuild(b);

    auto attackHero = [&](int i, long long x) {
        if (dead[i]) return;
        if (shield[i] > 0) { shield[i]--; return; }
        hp[i] -= x;
        if (hp[i] < 0) dead[i] = 1;
    };

    int Q;
    cin >> Q;
    while (Q--) {
        int T;
        cin >> T;
        if (T == 1 || T == 2) {
            int L, R;
            long long x;
            cin >> L >> R >> x;
            int bl = blockOf(L), br = blockOf(R);
            if (T == 1) {
                if (bl == br) {
                    push(bl);
                    for (int i = L; i <= R; i++) {
                        // shield values are materialised after push
                        attackHero(i, x);
                    }
                    rebuild(bl);
                } else {
                    // left partial
                    push(bl);
                    for (int i = L; i <= blockR(bl); i++) attackHero(i, x);
                    rebuild(bl);
                    // right partial
                    push(br);
                    for (int i = blockL(br); i <= R; i++) attackHero(i, x);
                    rebuild(br);
                    // full blocks
                    for (int b = bl + 1; b <= br - 1; b++) {
                        Block& B_ = blk[b];
                        if (B_.aliveCnt == 0) continue;
                        if (B_.minShield >= 1) {
                            B_.lazyShield += 1;
                            B_.minShield -= 1;
                            B_.maxShield -= 1;
                        } else if (B_.maxShield == 0) {
                            B_.lazyAdd -= x;
                            applyDeaths(b);
                        } else {
                            push(b);
                            for (int i = blockL(b); i <= blockR(b); i++) attackHero(i, x);
                            rebuild(b);
                        }
                    }
                }
            } else {  // heal
                if (bl == br) {
                    push(bl);
                    for (int i = L; i <= R; i++) if (!dead[i]) hp[i] += x;
                    rebuild(bl);
                } else {
                    push(bl);
                    for (int i = L; i <= blockR(bl); i++) if (!dead[i]) hp[i] += x;
                    rebuild(bl);
                    push(br);
                    for (int i = blockL(br); i <= R; i++) if (!dead[i]) hp[i] += x;
                    rebuild(br);
                    for (int b = bl + 1; b <= br - 1; b++) {
                        Block& B_ = blk[b];
                        if (B_.aliveCnt == 0) continue;
                        B_.lazyAdd += x;
                    }
                }
            }
        } else if (T == 3) {
            int h;
            cin >> h;
            int b = blockOf(h);
            push(b);
            shield[h] += 1;
            rebuild(b);
        } else {  // queries 4 (dead) and 5 (near-dead)
            int L, R;
            cin >> L >> R;
            int bl = blockOf(L), br = blockOf(R);
            long long ans = 0;
            auto countOne = [&](int i) {
                if (T == 4) { if (dead[i]) ans++; }
                else if (!dead[i] && hp[i] + blk[blockOf(i)].lazyAdd == 0) ans++;
            };
            if (bl == br) {
                for (int i = L; i <= R; i++) countOne(i);
            } else {
                for (int i = L; i <= blockR(bl); i++) countOne(i);
                for (int i = blockL(br); i <= R; i++) countOne(i);
                for (int b = bl + 1; b <= br - 1; b++) {
                    Block& B_ = blk[b];
                    if (T == 4) {
                        ans += B_.deadCnt;
                    } else {
                        // alive heroes with base hp == -lazyAdd
                        long long target = -B_.lazyAdd;
                        auto& v = B_.sortedAlive;
                        int lo = B_.head, hi = (int)v.size();
                        // binary search over hp values
                        int l = lo, r = hi;
                        while (l < r) { int m = (l + r) / 2; if (hp[v[m]] < target) l = m + 1; else r = m; }
                        int first = l;
                        l = lo; r = hi;
                        while (l < r) { int m = (l + r) / 2; if (hp[v[m]] <= target) l = m + 1; else r = m; }
                        ans += l - first;
                    }
                }
            }
            cout << ans << "\n";
        }
    }
    return 0;
}
