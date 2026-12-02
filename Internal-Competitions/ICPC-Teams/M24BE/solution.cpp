// M24BE Elegant Passes
// M strategies over N classmates. Type 1: a straight pass U -> V,
// always valid, starts at U and ends at V. Type 2: a sequence of
// X_i strategies performed in order; it has no starting point of
// its own -- it starts where its first component starts and ends
// where its last component ends. A type 2 strategy is invalid if
// any component is invalid (in particular if it indirectly refers
// to itself, so it can never be resolved into straight passes), or
// if some component ends with a different classmate than the next
// component starts with. Resolution is a memoised DFS over the
// reference graph (iterative, since chains can be 2e5 deep); a
// back edge to a strategy still being resolved makes the strategy
// that uses it invalid, and the failure propagates down the
// resolution stack to the cycle and to every dependent.
// Total work O(M + sum X_i).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> type(M + 1);
    vector<int> U(M + 1), V(M + 1);
    vector<vector<int>> comp(M + 1);
    for (int i = 1; i <= M; i++) {
        int T; cin >> T;
        type[i] = T;
        if (T == 1) {
            cin >> U[i] >> V[i];
        } else {
            int X; cin >> X;
            comp[i].resize(X);
            for (int j = 0; j < X; j++) cin >> comp[i][j];
        }
    }
    const int UNVISITED = 0, ACTIVE = 1, DONE = 2;
    vector<int> state(M + 1, UNVISITED);
    vector<char> valid(M + 1, 0);
    vector<int> startAt(M + 1, -1), endAt(M + 1, -1);
    struct Frame { int v; size_t child; int start; int prevEnd; bool ok; };
    vector<Frame> st;
    // Deliver a finished strategy's result to the parent frame now
    // on top of the stack (the parent consumed it as a component).
    auto deliver = [&](int v) {
        if (st.empty()) return;
        Frame &p = st.back();
        if (!valid[v]) p.ok = false;
        else if (p.start == -1) { p.start = startAt[v]; p.prevEnd = endAt[v]; }
        else if (p.prevEnd != startAt[v]) p.ok = false;
        else p.prevEnd = endAt[v];
    };
    for (int s = 1; s <= M; s++) {
        if (state[s] != UNVISITED) continue;
        state[s] = ACTIVE;
        st.push_back({s, 0, -1, -1, true});
        while (!st.empty()) {
            Frame &fr = st.back();
            int v = fr.v;
            if (type[v] == 1) {
                valid[v] = 1; startAt[v] = U[v]; endAt[v] = V[v];
                state[v] = DONE;
                st.pop_back();
                deliver(v);
                continue;
            }
            if (fr.child < comp[v].size()) {
                int c = comp[v][fr.child++];
                if (state[c] == DONE) {
                    if (!valid[c]) fr.ok = false;
                    else if (fr.start == -1) { fr.start = startAt[c]; fr.prevEnd = endAt[c]; }
                    else if (fr.prevEnd != startAt[c]) fr.ok = false;
                    else fr.prevEnd = endAt[c];
                } else if (state[c] == ACTIVE) {
                    // Back edge: c lies on a reference cycle and can
                    // never be resolved, so v is invalid; when the
                    // frames below complete they will see an invalid
                    // child and become invalid in turn, which marks
                    // the whole cycle and its dependents.
                    fr.ok = false;
                } else {
                    state[c] = ACTIVE;
                    st.push_back({c, 0, -1, -1, true});
                }
                continue;
            }
            if (fr.ok && fr.start != -1) {
                valid[v] = 1; startAt[v] = fr.start; endAt[v] = fr.prevEnd;
            } else {
                valid[v] = 0;
            }
            state[v] = DONE;
            st.pop_back();
            deliver(v);
        }
    }
    vector<int> bad;
    for (int i = 1; i <= M; i++) if (!valid[i]) bad.push_back(i);
    cout << bad.size() << "\n";
    for (size_t i = 0; i < bad.size(); i++) {
        if (i) cout << ' ';
        cout << bad[i];
    }
    if (!bad.empty()) cout << "\n";
    return 0;
}
