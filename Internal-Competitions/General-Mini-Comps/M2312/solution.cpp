#include <bits/stdc++.h>
using namespace std;

// M2312 Move Pads II. The player stands on Stone floors and
// performs the instruction sequence S one instruction at a time.
// An instruction moves him in direction S_t; entering an Ice
// floor (#) keeps the direction, entering a Move Pad turns him
// to the pad's direction, and the instruction ends when he enters
// a Stone floor. Type-1 events change one Stone cell into an Ice
// floor or a Move Pad, taking effect just after the T-th
// instruction is taken (before the player reaches the next cell,
// so it can affect that very instruction's slide). Type-2 events
// ask for the position after instruction T, or -1 if some
// instruction up to T never terminates.
//
// The events are processed in one forward pass (their times are
// strictly increasing). Slides are resolved on the functional
// graph of states (non-Stone cell, travel direction): each state
// either exits to a Stone cell or loops forever. Results are
// memoised; every walked state is registered under its exit
// cell, and when a cell changes (Stone cells change at most
// once), exactly the states that used to exit there are
// invalidated. Looping states never change, because a loop uses
// only non-Stone cells, which never change again.

using ll = long long;
struct PairHash {
    size_t operator()(const long long &k) const noexcept { return std::hash<long long>{}(k * 1000000007LL); }
};
static inline ll key2(ll x, ll y) {
    return (x + 2000000000LL) * 4000000001LL + (y + 2000000000LL);
}
static inline ll stateKey(ll x, ll y, int d) { return key2(x, y) * 4 + d; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll Rs, Cs;
    if (!(cin >> N >> Rs >> Cs)) return 0;
    string S; cin >> S;
    int Q; cin >> Q;
    struct Event { int type; int T; ll x, y; char d; };
    vector<Event> ev(Q);
    for (int i = 0; i < Q; i++) {
        cin >> ev[i].type >> ev[i].T;
        if (ev[i].type == 1) cin >> ev[i].x >> ev[i].y >> ev[i].d;
    }
    const int dx[4] = {-1, 1, 0, 0}; // U D L R (x is the row)
    const int dy[4] = {0, 0, -1, 1};
    auto dirOf = [&](char c) {
        return c == 'U' ? 0 : c == 'D' ? 1 : c == 'L' ? 2 : 3;
    };
    unordered_map<ll, char, PairHash> floorType; // non-Stone cells only
    floorType.reserve(Q * 2);
    // memo: state -> exit cell key, or -1 for loop
    unordered_map<ll, ll, PairHash> memo;
    memo.reserve(Q * 8);
    unordered_map<ll, vector<ll>, PairHash> exitIndex; // exit cell key -> states
    exitIndex.reserve(Q * 2);

    // Resolve entering cell (x, y) [non-Stone] with direction d.
    // Returns the Stone cell key where the slide stops, or -1 on a loop.
    vector<ll> walkPath;
    function<ll(ll, ll, int)> resolve = [&](ll x, ll y, int d) -> ll {
        walkPath.clear();
        ll cx = x, cy = y;
        int cd = d;
        ll result;
        unordered_set<ll, PairHash> inWalk;
        while (true) {
            ll sk = stateKey(cx, cy, cd);
            auto it = memo.find(sk);
            if (it != memo.end()) { result = it->second; break; }
            if (inWalk.count(sk)) { result = -1; break; }
            inWalk.insert(sk);
            walkPath.push_back(sk);
            char f = floorType[key2(cx, cy)];
            int nd = (f == '#') ? cd : dirOf(f);
            ll nx = cx + dx[nd], ny = cy + dy[nd];
            if (!floorType.count(key2(nx, ny))) { result = key2(nx, ny); break; }
            cx = nx; cy = ny; cd = nd;
        }
        for (ll sk : walkPath) {
            memo[sk] = result;
            if (result != -1) exitIndex[result].push_back(sk);
        }
        return result;
    };

    ll px = Rs, py = Cs;
    int curT = 0; // instructions performed so far
    bool dead = false; // an instruction never terminated
    size_t ei = 0;
    // pending type-1 events keyed by their T (times strictly increase,
    // so events are consumed in order)
    for (size_t e = 0; e < ev.size(); e++) {
        const Event &event = ev[e];
        int T = event.T;
        if (!dead) {
            while (curT < T) {
                int t = curT + 1;
                // apply the type-1 change scheduled at this instruction
                if (event.type == 1 && event.T == t) {
                    ll ck = key2(event.x, event.y);
                    auto ix = exitIndex.find(ck);
                    if (ix != exitIndex.end()) {
                        for (ll sk : ix->second) memo.erase(sk);
                        exitIndex.erase(ix);
                    }
                    floorType[ck] = event.d;
                }
                int d = dirOf(S[t - 1]);
                ll nx = px + dx[d], ny = py + dy[d];
                if (!floorType.count(key2(nx, ny))) {
                    px = nx; py = ny;
                } else {
                    ll res = resolve(nx, ny, d);
                    if (res == -1) { dead = true; break; }
                    // decode exit cell key
                    ll ex = res / 4000000001LL - 2000000000LL;
                    ll ey = res % 4000000001LL - 2000000000LL;
                    px = ex; py = ey;
                }
                curT = t;
            }
        }
        if (event.type == 2) {
            if (dead) cout << -1 << "\n";
            else cout << px << ' ' << py << "\n";
        }
    }
    return 0;
}
