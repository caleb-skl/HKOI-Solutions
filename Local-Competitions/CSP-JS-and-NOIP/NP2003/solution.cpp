#include <bits/stdc++.h>
using namespace std;

// NP2003: build the expression tree from the postfix token
// stream (children are always created before their parent, so
// node values are computed in creation order). Then propagate
// "flipping this node flips the root" downwards in reverse
// creation order: for an AND node a child matters iff the
// other child is 1; for OR iff the other child is 0; NOT
// passes it through. A query on xi is answered by the root
// value, flipped iff xi's leaf is marked.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!getline(cin, s)) return 0;
    int n;
    cin >> n;
    vector<int> initv(n + 1);
    for (int i = 1; i <= n; i++) cin >> initv[i];
    // node: type 0 = leaf, 1 = AND, 2 = OR, 3 = NOT
    vector<int> tp;
    vector<int> lc, rc, leafVar;
    tp.reserve(2 * n); lc.reserve(2 * n); rc.reserve(2 * n); leafVar.reserve(2 * n);
    vector<int> st;
    vector<int> leafNode(n + 1, -1);
    // tokenise by spaces
    size_t i = 0, L = s.size();
    auto newNode = [&](int t, int a, int b, int var) {
        tp.push_back(t); lc.push_back(a); rc.push_back(b); leafVar.push_back(var);
        return (int)tp.size() - 1;
    };
    while (i < L) {
        if (s[i] == ' ') { i++; continue; }
        if (s[i] == 'x') {
            i++;
            int v = 0;
            while (i < L && isdigit((unsigned char)s[i])) { v = v * 10 + (s[i] - '0'); i++; }
            int id = newNode(0, -1, -1, v);
            leafNode[v] = id;
            st.push_back(id);
        } else if (s[i] == '!') {
            i++;
            int a = st.back(); st.pop_back();
            st.push_back(newNode(3, a, -1, 0));
        } else {  // & or |
            int t = (s[i] == '&') ? 1 : 2;
            i++;
            int b = st.back(); st.pop_back();
            int a = st.back(); st.pop_back();
            st.push_back(newNode(t, a, b, 0));
        }
    }
    int N = tp.size();
    vector<char> val(N);
    for (int id = 0; id < N; id++) {
        if (tp[id] == 0) val[id] = (char)initv[leafVar[id]];
        else if (tp[id] == 1) val[id] = val[lc[id]] & val[rc[id]];
        else if (tp[id] == 2) val[id] = val[lc[id]] | val[rc[id]];
        else val[id] = !val[lc[id]];
    }
    int root = st.back();
    vector<char> affects(N, 0);
    affects[root] = 1;
    for (int id = N - 1; id >= 0; id--) {
        if (!affects[id]) continue;
        if (tp[id] == 1) {
            if (val[rc[id]]) affects[lc[id]] = 1;
            if (val[lc[id]]) affects[rc[id]] = 1;
        } else if (tp[id] == 2) {
            if (!val[rc[id]]) affects[lc[id]] = 1;
            if (!val[lc[id]]) affects[rc[id]] = 1;
        } else if (tp[id] == 3) {
            affects[lc[id]] = 1;
        }
    }
    int rootVal = val[root];
    int qq;
    cin >> qq;
    while (qq--) {
        int v;
        cin >> v;
        cout << (affects[leafNode[v]] ? (rootVal ^ 1) : rootVal) << "\n";
    }
    return 0;
}
