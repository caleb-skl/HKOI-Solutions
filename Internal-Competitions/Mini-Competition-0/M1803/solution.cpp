// M1803 I love you I love you
// Within each sentence, repeatedly delete the consecutive
// word triple "I love you" (case-sensitive) until none
// remains; a stack computes the fully reduced word list
// directly.  Sentences left empty are dropped, and the
// survivors are rejoined in the original format.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line, all;
    while (std::getline(cin, line)) {
        if (!all.empty()) all += "\n";
        all += line;
    }
    // split into sentences on '.'
    vector<vector<string>> sentences;
    string cur;
    vector<string> chunks;
    for (char ch : all) {
        if (ch == '.') { chunks.push_back(cur); cur.clear(); }
        else cur += ch;
    }
    for (auto& chunk : chunks) {
        // words of this sentence
        vector<string> words;
        string w;
        stringstream ss(chunk);
        while (ss >> w) words.push_back(w);
        // stack reduction
        vector<string> st;
        for (auto& word : words) {
            st.push_back(word);
            while (st.size() >= 3) {
                size_t n = st.size();
                if (st[n - 3] == "I" && st[n - 2] == "love" && st[n - 1] == "you") {
                    st.pop_back(); st.pop_back(); st.pop_back();
                } else break;
            }
        }
        if (!st.empty()) sentences.push_back(st);
    }
    string out;
    for (size_t i = 0; i < sentences.size(); i++) {
        if (i) out += " ";
        for (size_t j = 0; j < sentences[i].size(); j++) {
            if (j) out += " ";
            out += sentences[i][j];
        }
        out += ".";
    }
    cout << out << "\n";
    return 0;
}
