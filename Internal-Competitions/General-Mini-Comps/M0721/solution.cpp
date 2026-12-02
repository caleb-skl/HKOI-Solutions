// M0721 Cube
// Minimum operations to turn a 3x3x3 binary cube into a target
// state.  Cells are indexed layer-major (0 = top layer), then
// front-to-back, then left-to-right, matching the input order.
// Operations (each costs 1):
//   shift up    -- the top layer moves to the bottom
//                  (layers cycle: new = old middle, bottom, top)
//   shift front -- the front slab moves to the back, similarly
//   shift left  -- the left slab moves to the right, similarly
//   toggle      -- XOR with the fixed toggle cube
// The statement guarantees an answer of at most 31 with at
// most 3,000,000 states reachable within that depth, so a
// plain BFS over the 27-bit state (visited = one byte per
// state, 128 MiB) is intended and fast.
#include <bits/stdc++.h>
using namespace std;

static inline uint32_t shiftUp(uint32_t s) {
    // new layer0 = old layer1, new layer1 = old layer2, new layer2 = old layer0
    return ((s >> 9) & 0x1FFu) | (((s >> 18) & 0x1FFu) << 9) | ((s & 0x1FFu) << 18);
}
static inline uint32_t shiftFront(uint32_t s) {
    uint32_t r = 0;
    for (int l = 0; l < 3; l++) {
        uint32_t ch = (s >> (l * 9)) & 0x1FFu;
        uint32_t r0 = ch & 7u, r1 = (ch >> 3) & 7u, r2 = (ch >> 6) & 7u;
        uint32_t nc = r1 | (r2 << 3) | (r0 << 6); // new f0 = old f1, f1 = old f2, f2 = old f0
        r |= nc << (l * 9);
    }
    return r;
}
static inline uint32_t shiftLeft(uint32_t s) {
    uint32_t r = 0;
    for (int l = 0; l < 3; l++) {
        for (int f = 0; f < 3; f++) {
            uint32_t row = (s >> (l * 9 + f * 3)) & 7u; // bit0 = left, bit1 = mid, bit2 = right
            uint32_t nr = ((row >> 1) & 3u) | ((row & 1u) << 2); // new left = old mid, mid = old right, right = old left
            r |= nr << (l * 9 + f * 3);
        }
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    uint32_t init = 0, mask = 0, target = 0;
    for (int i = 0; i < 27; i++) { int b; if (!(cin >> b)) return 0; if (b) init |= (1u << i); }
    for (int i = 0; i < 27; i++) { int b; if (!(cin >> b)) return 0; if (b) mask |= (1u << i); }
    for (int i = 0; i < 27; i++) { int b; if (!(cin >> b)) return 0; if (b) target |= (1u << i); }
    if (init == target) {
        cout << 0 << "\n";
        return 0;
    }
    vector<unsigned char> vis((size_t)1 << 27, 0);
    vector<uint32_t> q;
    q.reserve(3000000);
    q.push_back(init);
    vis[init] = 1;
    size_t head = 0;
    int depth = 0;
    while (head < q.size()) {
        size_t levelEnd = q.size();
        depth++;
        for (; head < levelEnd; head++) {
            uint32_t s = q[head];
            uint32_t ns[4] = {shiftUp(s), shiftFront(s), shiftLeft(s), s ^ mask};
            for (uint32_t t : ns) {
                if (t == target) {
                    cout << depth << "\n";
                    return 0;
                }
                if (!vis[t]) {
                    vis[t] = 1;
                    q.push_back(t);
                }
            }
        }
    }
    cout << -1 << "\n"; // unreachable per the statement's guarantee
    return 0;
}
