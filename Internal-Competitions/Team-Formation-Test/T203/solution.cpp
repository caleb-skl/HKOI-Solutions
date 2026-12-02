#include <bits/stdc++.h>
using namespace std;
struct Info {
    string s;
    int pref = 0, suff = 0;
    bool startsA = false, endsA = false, pure = false, hasA = false;
    vector<int> mid; // middle runs (excluding pref/suff runs), descending, top 2 kept
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; i++) cin >> S[i];
    vector<Info> infos;
    vector<string> pureStrs;
    long long totalPure = 0;
    for (auto &s : S) {
        Info in; in.s = s;
        int n = (int)s.size();
        vector<int> runs;
        for (int i = 0; i < n; ) {
            if (s[i] == 'a') { int j = i; while (j < n && s[j] == 'a') j++; runs.push_back(j - i); i = j; }
            else i++;
        }
        in.hasA = !runs.empty();
        in.startsA = (s[0] == 'a');
        in.endsA = (s[n - 1] == 'a');
        in.pure = in.hasA && (int)runs.size() == 1 && runs[0] == n;
        if (in.startsA) in.pref = runs[0];
        if (in.endsA) in.suff = runs.back();
        vector<int> mid;
        for (size_t i = 0; i < runs.size(); i++) {
            bool isPref = in.startsA && i == 0;
            bool isSuff = in.endsA && i == runs.size() - 1;
            if (!isPref && !isSuff) mid.push_back(runs[i]);
        }
        sort(mid.rbegin(), mid.rend());
        if (mid.size() > 2) mid.resize(2);
        in.mid = mid;
        if (in.pure) { pureStrs.push_back(s); totalPure += n; }
        else if (in.hasA) infos.push_back(in);
    }
    auto topKsum = [&](vector<int> vals) {
        sort(vals.rbegin(), vals.rend());
        long long sum = 0;
        for (int i = 0; i < (int)vals.size() && i < K; i++) sum += vals[i];
        return sum;
    };
    long long best = -1;
    vector<int> bestTuple;
    int bestGap = -1;
    bool bestAllPure = false;
    // candidate: all pure strings only
    if (!pureStrs.empty()) {
        best = totalPure;
        bestAllPure = true;
    }
    int M = infos.size();
    vector<int> tup;
    vector<char> used(M, 0);
    // evaluate current tuple with pure block at gap g (0..L), or g=-1 if no pures
    auto evaluate = [&](int g) -> long long {
        int L = (int)tup.size();
        vector<int> vals;
        for (int idx : tup) for (int v : infos[idx].mid) vals.push_back(v);
        // ends
        {
            int f = tup[0];
            long long v;
            if (g == 0 && totalPure > 0) v = totalPure + infos[f].pref;
            else v = infos[f].pref;
            if (v > 0) vals.push_back((int)v);
        }
        {
            int l = tup[L - 1];
            long long v;
            if (g == L && totalPure > 0) v = totalPure + infos[l].suff;
            else v = infos[l].suff;
            if (v > 0) vals.push_back((int)v);
        }
        // boundaries
        for (int b = 0; b + 1 < L; b++) {
            int s = infos[tup[b]].suff, p = infos[tup[b + 1]].pref;
            if (g == b + 1 && totalPure > 0) {
                vals.push_back((int)(s + totalPure + p));
            } else {
                if (s > 0 && p > 0) vals.push_back(s + p);
                else { if (s > 0) vals.push_back(s); if (p > 0) vals.push_back(p); }
            }
        }
        return topKsum(vals);
    };
    function<void()> dfs = [&]() {
        int L = (int)tup.size();
        if (L > 0) {
            if (totalPure > 0) {
                for (int g = 0; g <= L; g++) {
                    long long v = evaluate(g);
                    if (v > best) { best = v; bestTuple = tup; bestGap = g; bestAllPure = false; }
                }
            } else {
                long long v = evaluate(-1);
                if (v > best) { best = v; bestTuple = tup; bestGap = -1; bestAllPure = false; }
            }
        }
        if (L == 4) return;
        for (int i = 0; i < M; i++) if (!used[i]) {
            used[i] = 1; tup.push_back(i);
            dfs();
            tup.pop_back(); used[i] = 0;
        }
    };
    dfs();
    if (best < 0) { // no 'a' anywhere
        cout << 0 << "\n" << S[0] << "\n";
        return 0;
    }
    cout << best << "\n";
    vector<string> out;
    if (bestAllPure) {
        out = pureStrs;
    } else {
        for (int pos = 0; pos <= (int)bestTuple.size(); pos++) {
            if (pos == bestGap) for (auto &ps : pureStrs) out.push_back(ps);
            if (pos < (int)bestTuple.size()) out.push_back(infos[bestTuple[pos]].s);
        }
    }
    for (size_t i = 0; i < out.size(); i++) {
        if (i) cout << '-';
        cout << out[i];
    }
    cout << "\n";
    return 0;
}
