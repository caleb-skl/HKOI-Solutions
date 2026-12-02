// M1743 Tree Recovery II
// Two-mode encoding task.  Mode A receives an ordered rooted tree
// (children lists) and outputs a bit string; mode B receives the
// string and the preorder and must output the postorder.
// Encoding: the Dyck (parenthesis) word of a DFS -- '(' when a
// node is entered, ')' when it is left, written as bits ('(' is
// '0', ')' is '1') -- with the first '(' and last ')' omitted,
// i.e. 2N - 2 bits.  (The number of ordered trees with a given
// preorder is the Catalan number C(N-1), so ~2N bits are
// information-theoretically necessary in the worst case; the
// scoring gives 100% for L <= 99996, i.e. N <= 49999, and about
// 82% at N = 1e5.)  Mode B replays the word with a stack against
// the preorder to rebuild the children lists and then emits the
// postorder.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char C;
    if (!(cin >> C)) return 0;
    if (C == 'A') {
        int N;
        cin >> N;
        vector<vector<int>> children(N + 1);
        vector<int> parent(N + 1, 0);
        for (int i = 1; i <= N; i++) {
            int k;
            cin >> k;
            children[i].resize(k);
            for (int j = 0; j < k; j++) {
                cin >> children[i][j];
                parent[children[i][j]] = i;
            }
        }
        int root = 1;
        for (int i = 1; i <= N; i++) if (parent[i] == 0) root = i;
        string msg;
        msg.reserve(2 * (size_t)N);
        // iterative DFS: (node, next child index); emit '0' on
        // entry ('(') and '1' on exit (')')
        vector<pair<int, size_t>> st;
        st.push_back({root, 0});
        msg.push_back('0');
        while (!st.empty()) {
            int u = st.back().first;
            size_t& idx = st.back().second;
            if (idx < children[u].size()) {
                int v = children[u][idx++];
                msg.push_back('0');
                st.push_back({v, 0});
            } else {
                msg.push_back('1');
                st.pop_back();
            }
        }
        // drop the first '(' and the last ')'
        if (msg.size() >= 2) msg = msg.substr(1, msg.size() - 2);
        else msg.clear();
        cout << msg << "\n";
        return 0;
    }
    // Mode B
    string line;
    getline(cin, line); // consume end of the mode line
    string msg;
    getline(cin, msg);
    vector<int> preorder;
    int x;
    while (cin >> x) preorder.push_back(x);
    int N = (int)preorder.size();
    string word = "0" + msg + "1";
    vector<vector<int>> children(N + 1);
    vector<int> stack;
    size_t pi = 0;
    for (char ch : word) {
        if (ch == '0') {
            int node = preorder[pi++];
            if (!stack.empty()) children[stack.back()].push_back(node);
            stack.push_back(node);
        } else {
            stack.pop_back();
        }
    }
    int root = preorder[0];
    // postorder, iterative
    vector<int> out;
    out.reserve(N);
    vector<pair<int, size_t>> st;
    st.push_back({root, 0});
    while (!st.empty()) {
        int u = st.back().first;
        size_t& idx = st.back().second;
        if (idx < children[u].size()) {
            int v = children[u][idx++];
            st.push_back({v, 0});
        } else {
            out.push_back(u);
            st.pop_back();
        }
    }
    for (int i = 0; i < N; i++) {
        if (i) cout << ' ';
        cout << out[i];
    }
    cout << "\n";
    return 0;
}
