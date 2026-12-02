// PL23G - GPT Intrusion
// The submitted text is definitely ChatGPT-generated iff it
// consists of exactly 500 arbitrary characters followed by the
// sentence "As an AI model, my output is limited to 500
// characters." (55 characters) and one end-of-line character,
// and nothing else (total length 500 + 55 + 1 = 556). Line
// lengths count their end-of-line character, so the text is
// the concatenation of each input line plus '\n'.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string dummy;
    getline(cin, dummy);  // consume end of first line
    string text;
    for (int i = 0; i < N; i++) {
        string line;
        getline(cin, line);
        text += line;
        text += '\n';
    }
    const string sentence = "As an AI model, my output is limited to 500 characters.";
    bool ok = (int)text.size() == 500 + (int)sentence.size() + 1 &&
              text.compare(500, sentence.size(), sentence) == 0 &&
              text.back() == '\n';
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
