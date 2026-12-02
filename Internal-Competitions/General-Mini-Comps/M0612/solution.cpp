// M0612 Happy
// Strip Happy Markup Language labels.  Text is hidden exactly
// when its innermost enclosing label is [invisible]: text
// inside a colour label nested within [invisible] is shown
// (the statement's own example, and sample 2: "[invisible]I
// [red]R[/red]I[/invisible]" -> "R").  Labels are guaranteed
// properly nested, so a stack suffices; all other characters,
// including spaces, are preserved exactly.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string line;
    getline(cin, line);
    vector<string> st;
    string out;
    for (size_t i = 0; i < line.size();) {
        if (line[i] == '[') {
            size_t j = line.find(']', i);
            if (j == string::npos) break; // cannot happen per the guarantee
            string tag = line.substr(i + 1, j - i - 1);
            if (!tag.empty() && tag[0] == '/') {
                if (!st.empty()) st.pop_back();
            } else {
                st.push_back(tag);
            }
            i = j + 1;
        } else {
            if (st.empty() || st.back() != "invisible") out += line[i];
            i++;
        }
    }
    cout << out;
    return 0;
}
