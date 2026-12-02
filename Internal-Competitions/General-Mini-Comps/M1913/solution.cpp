// M1913 Electricity
//
// N power strips (1..N) and M appliances (N+1..N+M) form a forest: device i
// is plugged into f_i (0 = mains). Strip v has capacity c_v; appliance i
// draws r_i. Switch on a maximum-cardinality set of appliances such that for
// every strip v, the total current of switched-on appliances in v's subtree
// is at most c_v.
//
// Greedy, bottom-up. For each strip keep the multiset of ON currents in its
// subtree as a max-heap: merge the children's heaps (small-to-large), insert
// the strip's own appliance children, then drop the largest currents while
// the sum exceeds c_v. Appliances plugged straight into the mains are
// unconstrained and always on.
//
// Why it is optimal: call a set "prefix-optimal" in a subtree if, for every
// k, its k smallest elements form a minimum-sum feasible k-subset of that
// subtree. A leaf strip's kept set (smallest currents fitting its capacity)
// is prefix-optimal. Inductively, if every child's kept set is
// prefix-optimal, then any feasible set in v's subtree can be replaced,
// child by child, by equal-size prefixes of the children's kept sets without
// increasing any sum; so some optimum is a union of prefixes plus v's own
// appliances, and the best such choice under v's capacity is exactly the
// globally smallest currents — which is what merging and dropping the
// largest produces. The result is again prefix-optimal, completing the
// induction. Roots are independent, so maximising each maximises the total.
//
// Heaps are leftist heaps over a static node pool (meld in O(log n), no
// recursion-depth risk beyond O(log n)); strips are processed in an
// iterative post-order, so depth-5*10^5 chains are fine.
//
// Complexity: O((N + M) log M) time, O(N + M) memory.

#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastScanner() : idx(0), size(0) {}
    inline char nextChar() {
        if (idx >= size) {
            size = fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
    template <typename T>
    bool nextInt(T &out) {
        char ch; T sign = 1; T val = 0;
        ch = nextChar();
        if (!ch) return false;
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = nextChar();
            if (!ch) return false;
        }
        if (ch == '-') { sign = -1; ch = nextChar(); }
        for (; ch >= '0' && ch <= '9'; ch = nextChar())
            val = val * 10 + (ch - '0');
        out = val * sign;
        return true;
    }
} scanner;

// ---------- leftist max-heap over a node pool ----------
vector<int> hKey;    // current r_i
vector<int> hApp;    // appliance index
vector<int> hL, hR, hDist;

int meld(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (hKey[a] < hKey[b]) swap(a, b);      // larger key at the root
    hR[a] = meld(hR[a], b);
    if (hDist[hL[a]] < hDist[hR[a]]) swap(hL[a], hR[a]);
    hDist[a] = hDist[hR[a]] + 1;
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    long long T;
    if (!scanner.nextInt(N)) return 0;
    scanner.nextInt(M);
    scanner.nextInt(T);  // T is never defined in the statement; ignore it.

    int D = N + M;  // total devices, 1-indexed
    vector<int> f(D + 1);
    for (int i = 1; i <= D; ++i) scanner.nextInt(f[i]);
    vector<long long> cap(N + 1);
    for (int i = 1; i <= N; ++i) scanner.nextInt(cap[i]);
    vector<int> cur(D + 1, 0);  // currents, appliances only
    for (int i = N + 1; i <= D; ++i) scanner.nextInt(cur[i]);

    // Children lists via head/next arrays (each device has one parent).
    vector<int> headStrip(N + 1, -1), headAppl(N + 1, -1), nxt(D + 1, -1);
    vector<int> roots;
    for (int i = 1; i <= N; ++i)
        if (f[i] == 0) roots.push_back(i);
    for (int i = 1; i <= D; ++i) {
        int p = f[i];
        if (p < 1) continue;
        if (i <= N) { nxt[i] = headStrip[p]; headStrip[p] = i; }
        else        { nxt[i] = headAppl[p];  headAppl[p]  = i; }
    }

    // Iterative preorder from the roots; processing it in reverse is a
    // valid post-order (every parent precedes its children in preorder).
    vector<int> order;
    order.reserve(N);
    vector<int> stack = roots;
    while (!stack.empty()) {
        int v = stack.back(); stack.pop_back();
        order.push_back(v);
        for (int ch = headStrip[v]; ch != -1; ch = nxt[ch])
            stack.push_back(ch);
    }

    // Heap node pool: one node per appliance plugged into a strip.
    hKey.assign(M + 1, 0); hApp.assign(M + 1, 0);
    hL.assign(M + 1, 0);   hR.assign(M + 1, 0);
    hDist.assign(M + 1, 0);
    hDist[0] = -1;  // null node: dist -1 keeps leftist invariant arithmetic simple
    int pool = 0;

    vector<int> heapRoot(N + 1, 0);
    vector<int> heapSize(N + 1, 0);
    vector<long long> heapSum(N + 1, 0);
    vector<char> on(D + 1, 1);  // appliances start ON; pops switch them off

    for (int oi = (int)order.size() - 1; oi >= 0; --oi) {
        int v = order[oi];
        // Merge children's heaps, largest first (small-to-large). The base
        // child is skipped by identity: after the first meld the base root
        // changes, so comparing root values would meld the base heap into
        // itself when its child is visited later in the list.
        int base = 0, baseChild = -1, baseSize = -1;
        long long sum = 0;
        int sz = 0;
        for (int ch = headStrip[v]; ch != -1; ch = nxt[ch]) {
            if (heapRoot[ch] && heapSize[ch] > baseSize) {
                baseSize = heapSize[ch];
                base = heapRoot[ch];
                baseChild = ch;
            }
        }
        for (int ch = headStrip[v]; ch != -1; ch = nxt[ch]) {
            sum += heapSum[ch];
            sz += heapSize[ch];
            if (ch != baseChild && heapRoot[ch])
                base = meld(base, heapRoot[ch]);
        }
        // Insert v's own appliance children.
        for (int a = headAppl[v]; a != -1; a = nxt[a]) {
            ++pool;
            hKey[pool] = cur[a]; hApp[pool] = a;
            hL[pool] = hR[pool] = 0; hDist[pool] = 0;
            base = meld(base, pool);
            sum += cur[a];
            ++sz;
        }
        // Drop the largest currents while over capacity.
        while (base && sum > cap[v]) {
            int top = base;
            on[hApp[top]] = 0;
            sum -= hKey[top];
            --sz;
            base = meld(hL[top], hR[top]);
        }
        heapRoot[v] = base;
        heapSize[v] = sz;
        heapSum[v] = sum;
    }

    // Collect the appliances still on (mains appliances were never inserted
    // and are always on).
    string out;
    out.reserve(1 << 20);
    long long K = 0;
    for (int i = N + 1; i <= D; ++i) if (on[i]) ++K;
    out.append(to_string(K));
    out.push_back('\n');
    bool first = true;
    for (int i = N + 1; i <= D; ++i) if (on[i]) {
        if (!first) out.push_back(' ');
        first = false;
        out.append(to_string(i));
    }
    if (K > 0) out.push_back('\n');
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
