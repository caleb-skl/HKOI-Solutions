// M23BE E.164
// Match the dial-in code against the printed table. The only
// prefix overlap is +7 vs +76/+77, resolved by the table itself
// (Russia is "+7 except +76 and +77"; +76/+77 are Kazakhstan).
// Italy has two subscriber patterns: landline starts with 0 and
// has 6..12 digits in total; mobile starts with 3 and has
// exactly 10 digits. Longer initials are checked first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    string d = (S.size() && S[0] == '+') ? S.substr(1) : S;
    auto starts = [&](const string &p) { return d.rfind(p, 0) == 0; };
    string ans = "Invalid";
    if (starts("994")) {
        if ((int)d.size() - 3 == 7) ans = "Azerbaijan";
    } else if (starts("886")) {
        int len = (int)d.size() - 3;
        if (len == 9 || len == 10) ans = "Taiwan";
    } else if (starts("76") || starts("77")) {
        if ((int)d.size() - 2 == 9) ans = "Kazakhstan";
    } else if (starts("39")) {
        string sub = d.substr(2);
        if (!sub.empty() && sub[0] == '0' && (int)sub.size() >= 6 && (int)sub.size() <= 12)
            ans = "Italy";
        else if (!sub.empty() && sub[0] == '3' && (int)sub.size() == 10)
            ans = "Italy";
    } else if (starts("61")) {
        if ((int)d.size() - 2 == 9) ans = "Australia";
    } else if (starts("65")) {
        if ((int)d.size() - 2 == 8) ans = "Singapore";
    } else if (starts("81")) {
        if ((int)d.size() - 2 == 10) ans = "Japan";
    } else if (starts("98")) {
        if ((int)d.size() - 2 == 10) ans = "Iran";
    } else if (starts("7")) {
        if ((int)d.size() - 1 == 10) ans = "Russia";
    }
    cout << ans << "\n";
    return 0;
}
