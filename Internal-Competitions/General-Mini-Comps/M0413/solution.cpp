// M0413 Ambiguous Code
// Shortest bit string with two different segmentations into
// the given codewords (Sardinas-Patterson).  A state is a
// dangling suffix d: two partial parses whose strings differ
// by d (one is ahead).  Every dangling suffix is a suffix of
// some codeword, so the state set is finite and enumerated
// upfront.  Start states come from codeword pairs where one
// is a proper prefix of the other.  From d, append any
// codeword c to the behind parse: |c| < |d| leaves the
// dangling d[|c|:]; |c| > |d| flips the lead with dangling
// c[|d|:]; |c| == |d| closes an ambiguous message whose
// length is the ahead parse's length.  Edge weights (extra
// message length) are 0 or positive, so Dijkstra over the
// states gives the shortest ambiguous message; parent
// pointers replay the two parses to print it.  If no state
// can be closed, print 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> cw(N);
    for (int i = 0; i < N; i++) cin >> cw[i];
    // state universe: all suffixes of codewords
    unordered_map<string, int> id;
    vector<string> states;
    for (auto& w : cw)
        for (size_t i = 1; i < w.size(); i++) {
            string suf = w.substr(i);
            if (!id.count(suf)) {
                id[suf] = (int)states.size();
                states.push_back(suf);
            }
        }
    int S = states.size();
    const int INF = 1e9;
    vector<int> dist(S, INF), parent(S, -2), parentCw(S, -1);
    vector<pair<int, int>> startPair(S, {-1, -1}); // (behind cw, ahead cw)
    using Node = pair<int, int>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            if (cw[j].size() > cw[i].size() && cw[j].compare(0, cw[i].size(), cw[i]) == 0) {
                int s = id[cw[j].substr(cw[i].size())];
                if ((int)cw[j].size() < dist[s]) {
                    dist[s] = (int)cw[j].size();
                    parent[s] = -1;
                    startPair[s] = {i, j};
                    pq.push({dist[s], s});
                }
            }
        }
    int answerState = -1, answerLen = INF;
    vector<char> done(S, 0);
    while (!pq.empty()) {
        auto [du, s] = pq.top(); pq.pop();
        if (done[s]) continue;
        done[s] = 1;
        if (du >= answerLen) break;
        const string& d = states[s];
        bool closed = false;
        for (int c = 0; c < N; c++) {
            if (cw[c] == d) { answerState = s; answerLen = du; closed = true; break; }
        }
        if (closed) break;
        for (int c = 0; c < N; c++) {
            const string& w = cw[c];
            if (w.size() < d.size() && d.compare(0, w.size(), w) == 0) {
                auto it = id.find(d.substr(w.size()));
                if (it == id.end()) continue;
                int ns = it->second;
                if (du < dist[ns]) {
                    dist[ns] = du;
                    parent[ns] = s;
                    parentCw[ns] = c;
                    pq.push({du, ns});
                }
            } else if (w.size() > d.size() && w.compare(0, d.size(), d) == 0) {
                auto it = id.find(w.substr(d.size()));
                if (it == id.end()) continue;
                int ns = it->second;
                int ndu = du - (int)d.size() + (int)w.size();
                if (ndu < dist[ns]) {
                    dist[ns] = ndu;
                    parent[ns] = s;
                    parentCw[ns] = c;
                    pq.push({ndu, ns});
                }
            }
        }
    }
    if (answerState == -1) {
        cout << 0 << "\n";
        return 0;
    }
    // Replay the two parses from the start state.
    vector<int> chain;
    int s0 = answerState;
    while (parent[s0] != -1) {
        chain.push_back(parentCw[s0]);
        s0 = parent[s0];
    }
    reverse(chain.begin(), chain.end());
    auto [behindCw, aheadCw] = startPair[s0];
    string strA = cw[aheadCw], strB = cw[behindCw]; // A ahead, B behind
    bool bBehind = true;
    auto appendBehind = [&](int c) {
        if (bBehind) strB += cw[c];
        else strA += cw[c];
        if (strB.size() < strA.size()) bBehind = true;       // B shorter: B behind
        else if (strA.size() < strB.size()) bBehind = false; // A shorter: A behind
    };
    for (int c : chain) appendBehind(c);
    int closing = -1;
    for (int c = 0; c < N; c++) if (cw[c] == states[answerState]) closing = c;
    appendBehind(closing);
    const string& msg = (strA.size() >= strB.size()) ? strA : strB;
    cout << msg.size() << "\n" << msg << "\n";
    return 0;
}
