// M1744 Binary Search Tree
// The BST obtained by inserting a_1..a_N in order is exactly the
// Cartesian tree of the values sorted ascending (inorder) with
// heap priority = insertion index (earliest insertion highest).
// Build it with the standard O(N) stack algorithm after sorting,
// then report, for each a_i in input order, the values of its
// left and right children (0 if none).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];
    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return a[x] < a[y]; });
    // Cartesian tree over ord (inorder sequence), heap by index
    vector<int> L(N, -1), R(N, -1), par(N, -1);
    vector<int> st;
    for (int idx : ord) {
        int last = -1;
        while (!st.empty() && st.back() > idx) { // larger insertion index = lower priority
            last = st.back();
            st.pop_back();
        }
        if (!st.empty()) {
            R[st.back()] = idx;
            par[idx] = st.back();
        }
        L[idx] = last;
        if (last != -1) par[last] = idx;
        st.push_back(idx);
    }
    string out;
    out.reserve(N * 8);
    for (int i = 0; i < N; i++) {
        out += to_string(L[i] == -1 ? 0 : a[L[i]]);
        out += ' ';
        out += to_string(R[i] == -1 ? 0 : a[R[i]]);
        out += '\n';
    }
    cout << out;
    return 0;
}
